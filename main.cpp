#include <iostream>
#include <string>
#include <vector>

using namespace std;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long c = b;
        b = a % b;
        a = c;
    }
    return a;
}

long long extendedEuclid(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long g = extendedEuclid(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

long long findD(long long e, long long phi) {
    long long x, y;
    long long g = extendedEuclid(e, phi, x, y);

    if (g != 1) {
        return -1;
    }

    if (x < 0) {
        x = x + phi;
    }

    return x;
}

long long modPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp = exp / 2;
    }

    return result;
}

vector<long long> encryptText(string text, long long e, long long n) {
    vector<long long> encrypted;

    for (int i = 0; i < text.length(); i++) {
        long long m = (unsigned char)text[i];
        long long c = modPow(m, e, n);
        encrypted.push_back(c);
    }

    return encrypted;
}

string decryptText(vector<long long> encrypted, long long d, long long n) {
    string decrypted = "";

    for (int i = 0; i < encrypted.size(); i++) {
        long long m = modPow(encrypted[i], d, n);
        decrypted += (char)m;
    }

    return decrypted;
}

int main() {
    long long p, q;
    long long n, phi;
    long long e = 17;
    long long d;
    string text;

    cout << "Enter prime number p: ";
    cin >> p;

    cout << "Enter prime number q: ";
    cin >> q;

    cin.ignore();

    cout << "Enter text: ";
    getline(cin, text);

    n = p * q;
    phi = (p - 1) * (q - 1);

    if (gcd(e, phi) != 1) {
        cout << "e is not suitable";
        return 1;
    }

    d = findD(e, phi);

    if (n <= 255) {
        cout << "n <= 255";
        return 1;
    }

    vector<long long> encrypted = encryptText(text, e, n);
    string decrypted = decryptText(encrypted, d, n);

    cout << "RSA values:";
    cout << "n = " << n << endl;
    cout << "phi = " << phi << endl;
    cout << "e = " << e << endl;
    cout << "d = " << d << endl;

    cout << "Public key: (" << e << ", " << n << ")" << endl;
    cout << "Private key: (" << d << ", " << n << ")" << endl;

    cout << "Encrypted text: ";
    for (int i = 0; i < encrypted.size(); i++) {
        cout << encrypted[i] << " ";
    }

    cout << "Decrypted text: " << decrypted << endl;

    return 0;
}