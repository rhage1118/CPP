
#include <iostream>
#include <utility>
#include <vector>

#include "Vehicle.hpp"
#include "DerivedVehicle.hpp"

namespace {

template <typename T>
static void helper(T& /*input*/)
{
    std::cout << "============> lvalue helper selected\n";
}

template <typename T>
static void helper(T&& /*input*/)
{
    std::cout << "============> rvalue helper selected\n";
}

template <typename T>
static void helper(const T& /*input*/)
{
    std::cout << "============> const lvalue helper selected\n";
}

template <typename T>
static void perfect_forward(T&& input)
{
    // "input" is a perfect forward template
    // Because we are in template, we use std::forward to next level
    
    helper(std::forward<T>(input));
}

}

namespace cpp11 {

void main()
{
    std::cout << "---------- cpp11 main ---------- \n";

    {
        std::cout << "---------- cpp11 scope perfect forward ---------- \n";
        Vehicle v1;
        perfect_forward(v1);    // lvalue
    }

    {
        std::cout << "---------- cpp11 scope perfect forward ---------- \n";
        const Vehicle v2("c_maker", Red);
        perfect_forward(v2);    // const lvalue / const Vehicle
    }

    {
        std::cout << "---------- cpp11 scope perfect forward ---------- \n";
        perfect_forward(Vehicle());     // rvalue
    }

    {
        std::cout << "---------- cpp11 scope copy semantics ---------- \n";
        Vehicle v2("c_maker", Red);
        const Vehicle v3(v2);
    }

    {
        std::cout << "---------- cpp11 scope move semantics ---------- \n";
        Vehicle v1;
        Vehicle v2(std::move(v1));
    }
}

}
