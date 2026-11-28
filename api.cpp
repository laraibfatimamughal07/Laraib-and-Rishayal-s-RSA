// api.cpp - thin command-line bridge so the web UI can call YOUR rsa.cpp.
// It only CALLS your functions (rsa.h); rsa.cpp is not modified.
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include <vector>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include "rsa.h"
using namespace std;

static string q(const string &s) {
    string o = "\"";
    for (char c : s) { if (c == '"' || c == '\\') o += '\\'; o += c; }
    return o + "\"";
}
static uint64 num(const char *s) {
    string t = s;
    if (t.empty() || t.size() > 19) throw invalid_argument("Enter whole numbers only");
    for (char c : t) if (!isdigit((unsigned char)c)) throw invalid_argument("Enter whole numbers only");
    return strtoull(s, nullptr, 10);
}

static string handle(int argc, char **argv) {
    ostringstream out;
    try {
        if (argc < 2) throw invalid_argument("no command");
        string cmd = argv[1];
        if (cmd == "keygen" && argc == 5) {
            uint64 p = num(argv[2]), qq = num(argv[3]), e = num(argv[4]), n = 0, d = 0;
            generate_keys(p, qq, e, n, d);
            out << "{\"ok\":true,\"n\":" << q(to_string(n)) << ",\"e\":" << q(to_string(e))
                 << ",\"d\":" << q(to_string(d)) << ",\"k\":" << block_size(n) << "}";
        } else if (cmd == "encrypt" && argc == 5) {
            uint64 n = num(argv[2]), e = num(argv[3]);
            string text = argv[4], cleaned;
            int k = block_size(n);
            for (char c : text) if (isalpha((unsigned char)c)) cleaned += (char)toupper((unsigned char)c);
            string padded = cleaned;
            while (padded.length() % k != 0) padded += 'X';
            string letters, codes, ms;
            for (size_t i = 0; i < padded.size(); i++) {
                letters += (i ? "," : "") + q(string(1, padded[i]));
                codes += (i ? "," : "") + to_string(padded[i] - 'A');
            }
            for (size_t i = 0; i < padded.size(); i += k) {
                uint64 M = 0;
                for (int j = 0; j < k; j++) M = M * 100 + (padded[i + j] - 'A');
                ms += (i ? "," : "") + q(to_string(M));
            }
            string cipher = encrypt_text(text, n, e);
            out << "{\"ok\":true,\"k\":" << k << ",\"cleaned\":" << q(cleaned) << ",\"padded\":" << q(padded)
                 << ",\"letters\":[" << letters << "],\"codes\":[" << codes << "],\"M\":[" << ms
                 << "],\"cipher\":" << q(cipher) << "}";
        } else if (cmd == "decrypt" && argc == 5) {
            uint64 n = num(argv[2]), d = num(argv[3]);
            out << "{\"ok\":true,\"text\":" << q(decrypt_text(argv[4], n, d)) << "}";
        } else if (cmd == "break" && argc == 5) {   // same steps as your break_key.cpp
            uint64 n = num(argv[2]), e = num(argv[3]), p = 0;
            for (uint64 t = 2; t <= n / t; t++) if (n % t == 0) { p = t; break; }
            if (p == 0) throw invalid_argument("n is prime - nothing to factor");
            uint64 qq = n / p, phi = (p - 1) * (qq - 1), d = mod_inverse(e, phi);
            out << "{\"ok\":true,\"p\":" << q(to_string(p)) << ",\"q\":" << q(to_string(qq))
                 << ",\"phi\":" << q(to_string(phi)) << ",\"d\":" << q(to_string(d))
                 << ",\"text\":" << q(decrypt_text(argv[4], n, d)) << "}";
        } else throw invalid_argument("bad command");
    } catch (const exception &ex) {
        out << "{\"ok\":false,\"error\":" << q(ex.what()) << "}";
    }
    return out.str();
}

#ifdef __EMSCRIPTEN__
// Called from the browser (GitHub Pages build)
extern "C" EMSCRIPTEN_KEEPALIVE const char *rsa_call(const char *cmd, const char *a, const char *b, const char *c) {
    static string res;
    string x0 = "api", x1 = cmd, x2 = a, x3 = b, x4 = c;
    char *av[] = {&x0[0], &x1[0], &x2[0], &x3[0], &x4[0]};
    res = handle(5, av);
    return res.c_str();
}
#else
int main(int argc, char **argv) { cout << handle(argc, argv); return 0; }
#endif
