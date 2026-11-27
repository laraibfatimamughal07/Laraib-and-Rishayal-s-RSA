#include <iostream>
#include <string>
#include "rsa.h"
using namespace std;

int main()
{
    uint64 p, q, e, n = 0, d = 0;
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

        cout << "\n****GENERATED KEYS****\n";
        cout << "Public Key (n, e): (" << n << ", " << e << ")\n";
        cout << "Private Key d: " << d << endl;

        int k = block_size(n);
        cout << "Block Size: " << k << endl;
        // Clear input buffer
        cin.ignore(10000, '\n');

        string message;
        cout << "\nEnter message: ";
        getline(cin, message); // get INPUT OF MESSAGE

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
    }
    catch (const invalid_argument &ex)
    {
        cout << "\nError: " << ex.what() << endl;
    }

    return 0;
}
