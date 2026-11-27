#include <iostream>
#include "rsa.h"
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
    vector<long long> quotients;
    long long r0 = a;
    long long r1 = b;
    while (r1 != 0)
    {
        quotients.push_back(r0 / r1);
        long long temp = r0 % r1;
        r0 = r1;
        r1 = temp;
    }
    // r0 is the GCD
    /// BACK_SUBSTITUTION
    long long x = 1;
    long long y = 0;
    for (int i = quotients.size() - 1; i >= 0; i--)
    {
        long long q = quotients[i];
        long long temp = x;
        x = y;
        y = temp - q * y;
    }
    s = x;
    t = y;
    return r0;
}

uint64 mod_inverse(uint64 a, uint64 m)
{
    long long s, t;
    long long g = extended_gcd(a, m, s, t);
    if (g != 1)
    {
        throw invalid_argument("no inverse");
    }

    long long r = s % (long long)m;
    if (r < 0)
    {
        r += m;
    }
    return r;
}

bool is_prime(uint64 n)
{
    if (n < 2)
        return false;
    for (uint64 d = 2; d <= n / d; d++)
    {
        if (n % d == 0)
            return false;
    }
    return true;
}

void generate_keys(uint64 p, uint64 q, uint64 e, uint64 &n, uint64 &d)
{
    // check for COMPOSITE
    if (!is_prime(p) || !is_prime(q))
    {
        throw invalid_argument("p and q must be prime");
    }
    // check for SAME
    if (p == q)
    {
        throw invalid_argument("p and q must be different");
    }
    uint64 phi = (p - 1) * (q - 1);

    if (e <= 1 || e >= phi || gcd(e, phi) != 1)
    {
        throw invalid_argument("invalid e");
    }
    n = p * q;
    d = mod_inverse(e, phi);
}

uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
    if (M >= n)
    {
        throw invalid_argument("message block too large");
    } // block CAN'T be RECOVERED
    return mod_exp(M, e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
    if (C >= n)
    {
        throw invalid_argument("ciphertext block too large");
    } // block CAN'T be RECOVERED
    return mod_exp(C, d, n);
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
    int k = block_size(n);
    string clean = "";
    for (int i = 0; i < text.length(); i++)
    {
        if (isalpha(text[i])) // for ALPHABETS ONLY
        {
            clean += toupper(text[i]); // CONVERT TO UPPER CASE
        }
    }
    while (clean.length() % k != 0)
    {
        clean += 'X';
    } // PADDING for valid block SIZE
    string result = "";
    for (int i = 0; i < clean.length(); i += k)
    {
        uint64 M = 0;
        // Letterd are represented as num from 00-25
        for (int j = 0; j < k; j++)
        {
            M = M * 100 + (clean[i + j] - 'A');
        }
        // Encryption
        uint64 C = encrypt(M, n, e);

        string block = to_string(C);

        while (block.length() < to_string(n).length())
        {
            block = '0' + block; // for SAME LENGTH of allBLOCKS
        }

        if (result != "")
        {
            result += " ";
        }
        result += block;
    }

    return result;
}

string decrypt_text(const string &blocks, uint64 n, uint64 d)
{
    int k = block_size(n);
    string result = "";
    uint64 num = 0;
    bool has_digits = false;
    for (int i = 0; i <= blocks.length(); i++)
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