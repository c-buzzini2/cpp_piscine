/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbuzzini <cbuzzini@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 11:43:07 by cbuzzini          #+#    #+#             */
/*   Updated: 2026/11/08 10:27:16 by cbuzzini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <exception>
#include <sstream>
#include <limits>
#include <ctime>
#include <iomanip>

PmergeMe::PmergeMe(void)
{
}

PmergeMe::~PmergeMe(void)
{
}

PmergeMe::PmergeMe(const PmergeMe& src)
{
    *this = src;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& src)
{
    if (this != &src)
    {
        this->vec_values = src.vec_values;
        this->deq_values = src.deq_values;
    }
    return *this;
}

PmergeMe::PmergeMe(int argc, char** argv)
{
    for (int i = 1; i < argc; i++)
    {
        std::string         nb_string = static_cast<std::string>(argv[i]);
        int 				nb;
        std::istringstream	ss(nb_string);

        if (!(ss >> nb) || nb > std::numeric_limits<int>::max())
            throw (std::runtime_error("Invalid numeric value: " + nb_string));
        else if (!ss.eof())
            throw (std::runtime_error("Unexpected characters: " + nb_string));
        else if (nb < 0)
            throw (std::runtime_error("Negative number: " + nb_string));
        vec_values.push_back(nb);
        deq_values.push_back(nb);
    }
}

std::vector<int> PmergeMe::insertionOrder(int smaller_size)
{
    std::vector<int>    insert_order;
    int                 curr = 1;
    int                 prev = 1;
    int                 next;

    //I'm starting at i=1 because I've added the smallest number already
    while (curr < smaller_size)
    {
        next = curr + (2 * prev);
        if (next <= smaller_size)
        {
            for (int j = next; j > curr; j--)
                insert_order.push_back(j);
        }
        else
        {
            for (int j = smaller_size; j > curr; j--)
                insert_order.push_back(j);
        }
        prev = curr;
        curr = next;
    }
    // std::cout << "insertion order: ";
    // for (std::vector<int>::const_iterator it = insert_order.begin(); it != insert_order.end(); ++it)
    // {
    //     std::cout << *it << " ";
    // }
    // std::cout << std::endl;
    return (insert_order);
}

void PmergeMe::binaryInsertion(std::vector<int> &final_chain, int idx_to_insert,
                            int nb_to_compare, int idx_corresponding_big)
{
    int max = idx_corresponding_big;
    int min = 0;
    
    while (min != max)
    {
        int mid = min + (max - min) / 2;
        if (nb_to_compare == vec_values[final_chain[mid]])
        {
            final_chain.insert(final_chain.begin() + mid, idx_to_insert);
            return;
        }
        else if (nb_to_compare < vec_values[final_chain[mid]])
            max = mid;
        else
            min = mid + 1;
    }
    final_chain.insert(final_chain.begin() + min, idx_to_insert);
}



std::vector<int> PmergeMe::sortVector(std::vector<int> &idxs_to_order)
{
    int                 vec_size = idxs_to_order.size();
    std::vector<int>    unordered_idxs(idxs_to_order);
    int                 odd_one_out = -1;

    if (vec_size <= 1)
        return (idxs_to_order);
    if (vec_size % 2 != 0)
    {
        odd_one_out = unordered_idxs.back();
        unordered_idxs.pop_back();
        vec_size--;
    }

    std::vector<int>    bigger;
    std::vector<int>    smaller;
    std::vector<int>    lookup_partners(vec_values.size(), -1);

    for (int i = 0; i < vec_size; i += 2)
    {
        int idx1 = unordered_idxs[i];
        int idx2 = unordered_idxs[i + 1];
        if (vec_values[idx1] < vec_values[idx2])
        {
            smaller.push_back(idx1);
            bigger.push_back(idx2);
        }
        else
        {
            smaller.push_back(idx2);
            bigger.push_back(idx1);
        }
    }
    for (std::vector<int>::size_type i = 0; i < bigger.size(); i++) 
        lookup_partners[bigger[i]] = smaller[i];

    std::vector<int>    ordered_bigger = sortVector(bigger);
    std::vector<int>    final_chain(ordered_bigger);
    std::vector<int>    ordered_smaller;

    for(int i = 0, bigger_size = ordered_bigger.size(); i < bigger_size; i++)
    {
        ordered_smaller.push_back(lookup_partners[ordered_bigger[i]]);
    }
    if (odd_one_out != -1)
        ordered_smaller.push_back(odd_one_out);
    //the smaller partner of the smallest big is smaller than all bigs, so it goes at the beginning
    final_chain.insert(final_chain.begin(), ordered_smaller[0]);

    std::vector<int>    insert_order = insertionOrder(ordered_smaller.size());
    for (int i = 0, si = insert_order.size(); i < si; i++)
    {
        int pos_in_pend = insert_order[i] - 1;
        int idx_to_insert = ordered_smaller[pos_in_pend];
        int upper_bound;

        if (pos_in_pend == 0)
            continue;

        if (pos_in_pend < static_cast<int>(ordered_bigger.size()))
        {
            int partner = ordered_bigger[pos_in_pend];

            upper_bound = std::find(final_chain.begin(), final_chain.end(),
                                    partner) - final_chain.begin();
        }
        else
        {
            upper_bound = final_chain.size();
        }
        binaryInsertion(final_chain, idx_to_insert,vec_values[idx_to_insert],
                        upper_bound);
    }
    return (final_chain);
}


void PmergeMe::run(void)
{
    int                 range_size = vec_values.size();
    std::vector<int>    idxs_to_order(range_size);
    
	for (int i = 0; i < range_size; i++)
        idxs_to_order[i] = i;
    std::clock_t start = std::clock();
    std::vector<int> sorted_vec_idx = sortVector(idxs_to_order);
    std::clock_t end = std::clock();
    double time_vec = static_cast<double>(end - start)
                     / CLOCKS_PER_SEC * 1000000.0;
    
	std::deque<int>     idxs_to_order_deq(range_size);
	for (int i = 0; i < range_size; i++)
        idxs_to_order_deq[i] = i;
    start = std::clock();
    std::deque<int> sorted_idxs_dq = sortDeque(idxs_to_order_deq);
    end = std::clock();
    double time_deq = static_cast<double>(end - start)
                     / CLOCKS_PER_SEC * 1000000.0;

    std::cout << "Before: ";
    for (std::vector<int>::const_iterator it = vec_values.begin(); it != vec_values.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    std::cout << "After: ";
	std::deque<int>::const_iterator it_deq = sorted_idxs_dq.begin();
    for (std::vector<int>::const_iterator it = sorted_vec_idx.begin(); it != sorted_vec_idx.end(); ++it)
    {
        std::cout << vec_values[*it] << " ";
		if (vec_values[*it] != deq_values[*it_deq])
			throw (std::runtime_error("Sorting rendered different results for vec and deque"));
		it_deq++;
	}
    std::cout << std::endl;
    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Time to process a range of " << range_size
              << " elements with std::vector : " << time_vec << " us" << std::endl;
    
    std::cout << "Time to process a range of "
              << range_size
              << " elements with std::deque : "
              << time_deq << " us" << std::endl;
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> &idxs_to_order)
{
    int                 deq_size = idxs_to_order.size();
    std::deque<int>		unordered_idxs(idxs_to_order);
    int                 odd_one_out = -1;

    if (deq_size <= 1)
        return (idxs_to_order);
    if (deq_size % 2 != 0)
    {
        odd_one_out = unordered_idxs.back();
        unordered_idxs.pop_back();
        deq_size--;
    }

    std::deque<int>    bigger;
    std::deque<int>    smaller;
    std::deque<int>    lookup_partners(vec_values.size(), -1);

    for (int i = 0; i < deq_size; i += 2)
    {
        int idx1 = unordered_idxs[i];
        int idx2 = unordered_idxs[i + 1];
        if (vec_values[idx1] < vec_values[idx2])
        {
            smaller.push_back(idx1);
            bigger.push_back(idx2);
        }
        else
        {
            smaller.push_back(idx2);
            bigger.push_back(idx1);
        }
    }
    for (std::deque<int>::size_type i = 0; i < bigger.size(); i++) 
        lookup_partners[bigger[i]] = smaller[i];

    std::deque<int>    ordered_bigger = sortDeque(bigger);
    std::deque<int>    final_chain(ordered_bigger);
    std::deque<int>    ordered_smaller;

    for(int i = 0, bigger_size = ordered_bigger.size(); i < bigger_size; i++)
    {
        ordered_smaller.push_back(lookup_partners[ordered_bigger[i]]);
    }
    if (odd_one_out != -1)
        ordered_smaller.push_back(odd_one_out);

    final_chain.push_front(ordered_smaller[0]);

    std::vector<int>    insert_order = insertionOrder(ordered_smaller.size());
    for (int i = 0, si = insert_order.size(); i < si; i++)
    {
        int pos_in_pend = insert_order[i] - 1;
        int idx_to_insert = ordered_smaller[pos_in_pend];
        int upper_bound;

        if (pos_in_pend == 0)
            continue;

        if (pos_in_pend < static_cast<int>(ordered_bigger.size()))
        {
            int partner = ordered_bigger[pos_in_pend];

            upper_bound = std::find(final_chain.begin(), final_chain.end(),
                                    partner) - final_chain.begin();//do I need this minus here?
        }
        else
        {
            upper_bound = final_chain.size();
        }
        binaryInsertionDeq(final_chain, idx_to_insert,vec_values[idx_to_insert],
                        upper_bound);
    }
    return (final_chain);
}

void PmergeMe::binaryInsertionDeq(std::deque<int> &final_chain, int idx_to_insert,
                            int nb_to_compare, int idx_corresponding_big)
{
    int max = idx_corresponding_big;
    int min = 0;
    
    while (min != max)
    {
        int mid = min + (max - min) / 2;
        if (nb_to_compare == vec_values[final_chain[mid]])
        {
            final_chain.insert(final_chain.begin() + mid, idx_to_insert);
            return;
        }
        else if (nb_to_compare < vec_values[final_chain[mid]])
            max = mid;
        else
            min = mid + 1;
    }
    final_chain.insert(final_chain.begin() + min, idx_to_insert);
}