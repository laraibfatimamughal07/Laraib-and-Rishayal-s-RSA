#include <iostream>
#include <string>
#include <cctype>
#include "rsa.h"
using namespace std;

int main()
{
    uint64 p, q, e, n = 0, d = 0;
    while (true)
    {
        try
        {
            cout << "\n******RSA ENCRYPTION DEMO*******\n\n";
            cout << "Enter prime number p: ";
            cin >> p;
            cout << "Enter prime number q: ";
            cin >> q;

            cout << "Enter public exponent e: ";
            cin >> e;
            // RSA key GENERATION
            generate_keys(p, q, e, n, d);
            break;
        }
        catch (const invalid_argument &ex)
        {
            cout << "Error: " << ex.what() << endl;
        }
    }
    int k = block_size(n);
    cout << "Public Key: n= " << n << ", e= " << e << endl;
    cout << "Private Key: n= " << n << ", d= " << d << endl;
    cout << "Block size: " << k << " letters" << endl;

    cin.ignore(1000, '\n');
    string message;
    cout << "Message: ";
    getline(cin, message);

    string cleaned = "";
    for (int i = 0; i < message.length(); i++)
    {
        if (isalpha((unsigned char)message[i]))
        {
            cleaned += (char)toupper((unsigned char)message[i]);
        }
    }
    cout << "Cleaned: " << cleaned << endl;

    string padded = cleaned;
    while (padded.length() % k != 0)
    {
        padded += "X";
    }

    cout << "Plaintext blocks: ";
    for (int i = 0; i < padded.length(); i += k)
    {
        uint64 M = 0;
        for (int j = 0; j < k; j++)
            M = M * 100 + (padded[i + j] - 'A');
        cout << " " << M;
    }
    cout << endl;

    // ENCRYPTION
    string ciphertext = encrypt_text(message, n, e);

    cout << "\n****ENCRYPTION****\n";

    cout << "Original Message: " << message << endl;
    cout << "Ciphertext: " << ciphertext << endl;

    // DECRYPTION
    string recovered = decrypt_text(ciphertext, n, d);

    cout << "\n****DECRYPTION****\n";
    cout << "Recovered Message: " << recovered << endl;
    cout << "\nRSA demonstration completed successfully!\n";

    return 0;
}
