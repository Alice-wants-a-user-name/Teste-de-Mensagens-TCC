#pragma once
#ifndef UTILS_H
#define UTILS_H
#include "includes.h"
#define DECIMAL_PLACE_0 1
#define DECIMAL_PLACE_1 10 #define DECIMAL_PLACE_2 100 #define DECIMAL_PLACE_3 1000 #define DECIMAL_PLACE_4 10000 #define DECIMAL_PLACE_5 100000

typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned long long int uint64;
typedef signed char sint8;
typedef signed short sint16;
typedef signed int sint32;
typedef signed long long int sint64;

union data_handler_8
{
    uint8 array[sizeof (uint8)];
    uint8 _uint8;
    sint8 _sint8;
};
union data_handler_16
{
    uint8 array[sizeof (uint16)];
    uint16 _uint16;
    sint16 _sint16;
};
union data_handler_32
{
    uint8 array[sizeof (float)];
    uint32 _uint32;
    sint32 _sint32;
    float _float;
};
union data_handler_64
{
    uint8 array[sizeof (double)];
    uint64 _uint64;
    sint64 _sint64;
    double _double;
};
union data_handler_96
{
    uint8 array[sizeof (long double)];
    long double _long_double;
};
//extern void memcpy_reverse (void *dst, const void *src, uint32 n);
void memcpy_reverse (void *dst, const void *src, uint32 n);
class Utils
{
public:
    Utils();
    void memcpy_reverse (void *dst, const void *src, uint32 n);
};
#endif // UTILS_H
