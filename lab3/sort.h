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