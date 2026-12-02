#pragma once
#include "stats.h"
#include <vector>

stats shaker (std::vector<int> & vec)
{
    stats stat;
    if (vec.size()<2) return stat;

    size_t left = 0;
    size_t right = vec.size() - 1;
    bool swapped = true;

    while (swapped) 
    {
        swapped = false;
        for (size_t i = left; i < right; ++i) 
        {
            ++stat.comparison_count;
            if (vec[i] > vec[i + 1]) {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
                stat.copy_count += 3;
            }
        }
        --right;

        if (!swapped) break;
        
        swapped = false;
        for (size_t i = right; i > left; --i) {
            ++stat.comparison_count;
            if (vec[i - 1] > vec[i]) {
                std::swap(vec[i - 1], vec[i]);
                stat.copy_count += 3;
                swapped = true;
            }
        }
        ++left; 
    
    }
    return stat;
    }

    stats NTWMS (std::vector<int>& vec)
    {
        
        stats stat;
        if (vec.size()<2) return stat;
        std::vector<int> sorted (vec.size());
       
        while (true) 
        {
        size_t runs_count = 0; 
        size_t i = 0;
        size_t n = vec.size();
       

        while (i < n) 
        {
            
            size_t start1 = i;
            while (i + 1 < n) 
            {
                ++stat.comparison_count;
                if (vec[i] <= vec[i + 1]) {
                    ++i;
                } else {
                    break;
                }
            }
            size_t end1 = i;
            ++i; 

            if (i >= n) 
            {
                for (size_t k = start1; k <= end1; ++k) {
                    sorted[k] = vec[k];
                    ++stat.copy_count;
                }
                break;
            }
            size_t start2 = i;
            while (i + 1 < n)
             {
                ++stat.comparison_count;
                if (vec[i] <= vec[i + 1]) {
                    ++i;
                } else {
                    break;
                }
            }
            size_t end2 = i;
            ++i;
            size_t p1 = start1;
            size_t p2 = start2;
            size_t p3 = start1;
            
            while (p1 <= end1 && p2<=end2 )
            {
                ++stat.comparison_count;
                if (vec[p1]<= vec[p2])
                {
                    sorted[p3++] = vec[p1++];
                }
                else
                {
                    sorted[p3++] = vec[p2++];
                }
                ++stat.copy_count; 
            }
            while (p1 <= end1) 
            {
                sorted[p3++] = vec[p1++];
                ++stat.copy_count;
            }
            while (p2 <= end2) {
                sorted[p3++] = vec[p2++];
                ++stat.copy_count;
            }
            ++runs_count;
        }
         for (size_t k = 0; k<n; ++k)
            {
                if (vec[k]!=sorted[k])
                {
                    vec[k] = sorted[k];
                    ++stat.copy_count;
                }
            }
         if (runs_count == 0) break;
        }
        return stat;  
    }   