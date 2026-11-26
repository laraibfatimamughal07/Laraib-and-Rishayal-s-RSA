#include <iostream>
#include <rsa.h>
#include <vector>
#include <cctype>
using namespace std;

uint64 mul_mod(uint64 a, uint64 b, uint64 m)
{
    a = a % m;
    b = b % m;
    uint64 result = 0;
    while (b > 0)
    {
        if (b % 2 != 0)
            result = (result + a) % m;
        a = (a + a) % m;
        b /= 2;
    }
    return result;
}

uint64 mod_exp(uint64 b, uint64 n, uint64 m)
{
    uint64 x = 1 % m;
    uint64 power = b % m;
    while (n > 0)
    {
        if (n % 2 != 0)
            x = mul_mod(x, power, m);
        power = mul_mod(power, power, m);
        n /= 2;
    }
    return x;
}

uint64 gcd(uint64 a, uint64 b)
{
    while (b != 0)
    {
        uint64 temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

int main()
{
}