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

long long extended_gcd(long long a, long long b, long long &s, long long &t)
{
}

uint64 mod_inverse(uint64 a, uint64 m)
{
}

bool is_prime(uint64 n)
{
}

void generate_keys(uint64 p, uint64 q, uint64 e, uint64 &n, uint64 &d)
{
}

uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
}

uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
}

int block_size(uint64 n)
{
    if (n <= 25)
        throw invalid_argument("modulus too small");
    int k = 0;
    uint64 z = 25;
    while (z < n && k < 9)
    {
        k++;
        if (k < 9)
            z = z * 100 + 25;
    }
    return k;
}

string encrypt_text(const string &text, uint64 n, uint64 e)
{
}

string decrypt_text(const string &blocks, uint64 n, uint64 d)
{
    int k = block_size(n);
    string result = "";
    uint64 num = 0;
    bool has_digits = false;
    for (int i = 0; i < blocks.length(); i++)
    {
        if (i < blocks.length() && blocks[i] >= '0' && blocks[i] <= '9')
        {
            num = num * 10 + (blocks[i] - '0');
            has_digits = true;
        }
        else if (i == blocks.length() || blocks[i] == ' ')
        {
            if (has_digits)
            {
                uint64 M = decrypt(num, n, d);
                string chunk(k, ' ');
                for (int j = k - 1; j >= 0; j--)
                {
                    uint64 code = M % 100;
                    if (code > 25)
                    {
                        throw invalid_argument("invalid letter code");
                    }
                    chunk[j] = char('A' + code);
                    M /= 100;
                }
                result += chunk;
                num = 0;
                has_digits = false;
            }
        }
        else
        {
            throw invalid_argument("invalid character in ciphertext");
        }
    }
    return result;
}

int main()
{
}