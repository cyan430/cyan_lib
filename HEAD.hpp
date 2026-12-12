#ifndef CYAN_LIB_HEAD
#define CYAN_LIB_HEAD
#pragma once
//
#define cll long long
#if defined(__GNUC__)
    #define cyan_unlikely(x) __builtin_expect(!!(x), 0)
#else
    #define cyan_unlikely(x) (x)
#endif
#ifndef IF_PRINT_ERROR_EXIT
    #define IF_PRINT_ERROR_EXIT 0
#endif
//
#include<bits/stdc++.h>
#include"ansiopen.hpp"
using namespace std;

//
#endif