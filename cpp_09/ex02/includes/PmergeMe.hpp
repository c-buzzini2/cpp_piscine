/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbuzzini <cbuzzini@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 11:36:19 by cbuzzini          #+#    #+#             */
/*   Updated: 2026/11/30 14:03:03 by cbuzzini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <vector>
#include <iostream>
#include <deque>

class PmergeMe
{
    private:
        std::vector<int>    vec_values;
        std::deque<int>     deq_values;

        PmergeMe(void);
        std::vector<int> sortVector(std::vector<int> &idxs_to_order);
        std::vector<int> insertionOrder(int smaller_size);

    
    public:
        PmergeMe(int argc, char** argv);
        PmergeMe(unsigned int N);
        PmergeMe(const PmergeMe& src);
        ~PmergeMe(void);
        PmergeMe& operator=(const PmergeMe& src);
        
        void run(void);
};
