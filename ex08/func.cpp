#include <cstdint>
#include <string>
#include <stdlib.h>
#include <map>
#include <set>
#include <iostream>
#include <vector>

void print_vector(std::vector<int>& nums) {
    for (int x : nums) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

void print_nested_vector(std::vector<std::vector<int>>& nums) {
    for (std::vector<int>& inner : nums) {
        print_vector(inner);
    }
}

void recurse(std::vector<int> input, std::vector<int> curr_set, int idx, std::vector<std::vector<int>> &res)
{
    for (size_t i = idx + 1; i < input.size(); i++)
    {
        int curr_elem = input[i];
        curr_set.push_back(curr_elem);
        res.push_back(curr_set);
        recurse(input, curr_set, i, res);
        curr_set.pop_back();
    }
}

std::vector<std::vector<int>> powerset(std::vector<int> input)
{
    std::vector<std::vector<int>> res;
    res.push_back({});
    for (size_t i = 0; i < input.size(); i++)
    {
        int curr_elem = input[i];
        std::vector<int> curr_set = {curr_elem};
        res.push_back(curr_set);
        recurse(input, curr_set, i, res);
    }
    return res;
}

// int main()
// {
//     std::vector<int> input = {1,2,3,4};
//     std::vector<std::vector<int>> powset = powerset(input);

//     printf("==================\n");
//     print_nested_vector(powset);
// }
