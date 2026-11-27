#include <iostream>
#include <string>
#include "rsa.h"
using namespace std;
int main()
{
    uint64 n = 1000036000099;
    uint64 e = 65537;
    string ciphertext = "0614157364221 0502078796304 0031583460315";

    uint64 p = 2;
    while (n % p != 0)
        p++;
    uint64 q = n / p;

    uint64 fie = (p - 1) * (q - 1);
    uint64 d = mod_inverse(e, fie);

    string message = decrypt_text(ciphertext, n, d);

    cout << "p= " << p << endl;
    cout << "q= " << q << endl;
    cout << "Private Key d= " << d << endl;
    cout << "Decrypted message: " << message << endl;

    return 0;
}