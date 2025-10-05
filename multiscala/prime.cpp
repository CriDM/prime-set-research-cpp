// DELLA MONICA CRISTIAN  - MAT 0512119031
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <thread>
#include <mutex>
#include <gmp.h>
#include <gmpxx.h>

#include <chrono>
using namespace std::chrono;
using namespace std;

// Check if a number n passes all rules (Eratosthenes's sieve)
bool checkRules(const vector<string> &rules, const string &n)
{
    mpz_class nM(n), rM;

    for (const string &r : rules)
    {
        rM = mpz_class(r);
        if (rM < nM && nM % rM == 0)
        {
            return false; // If n is divisible by any rule, it fails
        }
    }

    return true;
}

// Thread function to sanitize a segment of primes and save them to a file
void threadSanization(int i, const vector<string> &prime, int start, int end, const vector<string> &rules, vector<string> *decomposed)
{
    stringstream buffer;
    ofstream output("./primeSet/" + to_string(i) + "prime.txt");

    for (int j = start; j < end && j < prime.size(); j++)
    {
        switch (mpz_probab_prime_p(mpz_class(prime[j]).get_mpz_t(), 30))
        {
        case 1: // n is probably prime
            if (checkRules(rules, prime[j]))
            {
                decomposed->push_back(prime[j]);
                buffer << prime[j] << "\n"; // Accumulate in the buffer
            }
            break;

        case 2: // n is definitely prime
            decomposed->push_back(prime[j]);
            buffer << prime[j] << "\n";
            break;

        default:
            break;
        }
    }

    output << buffer.str();
    output.close();
}

// Sanitize the list of primes using multiple threads
vector<string> sanitize(const vector<string> &prime)
{
    vector<string> rules;
    string a = prime.back();
    mpz_class aM(a);

    // Generate rules for Eratosthenes's sieve
    for (const string &p : prime)
    {
        mpz_class pM(p);
        if ((pM * pM) < aM)
        {
            rules.push_back(p);
        }
    }

    vector<thread> threads;
    int divide = 80, size = prime.size() / divide; // Number of threads
    vector<vector<string>> decomposed(divide + 1);

    // Create and start threads
    for (int i = 0; i < divide; i++)
    {
        threads.push_back(thread(threadSanization, i, cref(prime), i * size, (i + 1) * size, cref(rules), (&decomposed[i])));
    }

    // Wait for all threads to finish
    for (auto &t : threads)
    {
        t.join();
    }

    // Combine results from all threads
    vector<string> newPrime;
    for (const auto &d : decomposed)
    {
        newPrime.insert(newPrime.end(), d.begin(), d.end());
    }

    return newPrime;
}

// Remove multiples of a given number from the list of primes
vector<string> removeMultiple(vector<string> *prime, const string &max)
{
    mpz_class maxM(max);
    vector<string> newPrime;

    for (string &p : *prime)
    {
        mpz_class pM(p);
        if ((pM % maxM) != 0)
        {
            newPrime.push_back(p);
        }
    }

    return newPrime;
}

// Thread function to generate primes
void threadGeneratePrime(int maxPrime, int i, const vector<string> &prime, vector<string> *decomposed, const string a)
{
    mpz_class nP;
    for (int j = 0; j < maxPrime; j++)
    {
        nP = (mpz_class(a) * i) - mpz_class(prime.at(maxPrime - j - 1));

        if (nP > mpz_class(prime.back()))
            decomposed->push_back(nP.get_str());
    }
}

// Generate primes up to a certain level
void generatePrime(vector<string> *prime, vector<string> generator, int level, const int &maxLevel, int k = 1)
{
    int maxPrime = prime->size();
    mpz_class a = 1;

    // Multiply all elements in generator to get 'a'
    for (const string &n : generator)
    {
        a *= mpz_class(n);
    }

    vector<thread> threads;
    vector<vector<string>> decomposed(50);
    decomposed[k] = vector<string>();

    // Start the first thread
    thread starter = thread(threadGeneratePrime, maxPrime, k, cref(*prime), &decomposed[k], a.get_str());
    starter.join();

    // Insert results from the first thread
    for (const auto &d : decomposed)
    {
        prime->insert(prime->end(), d.begin(), d.end());
    }
    decomposed[k].clear();

    // Create and start remaining threads
    for (int i = k + 1; i <= (level == 8 ? 2 : mpz_class(prime->at(2))); i++)
    {
        decomposed[i] = vector<string>();
        threads.push_back(thread(threadGeneratePrime, maxPrime, i, cref(*prime), &decomposed[i], a.get_str()));
    }

    // Wait for all threads to finish
    for (auto &t : threads)
    {
        t.join();
    }

    // Insert results from all threads
    for (const auto &d : decomposed)
    {
        prime->insert(prime->end(), d.begin(), d.end());
    }

    //[-1, 1, first prime generated]
    generator.push_back(prime->at(2));

    // Recursive generation up to maxLevel
    if (level < maxLevel)
    {
        *prime = removeMultiple(prime, prime->at(2));
        generatePrime(prime, generator, level + 1, maxLevel, 2);
    }

    reverse(prime->begin(), prime->end());
    if (level == maxLevel - 1)
    {
        prime->pop_back();
        prime->pop_back();
    }
    prime->push_back(generator.back());
    reverse(prime->begin(), prime->end());
}

// Main function
int main()
{

    // auto start = high_resolution_clock::now(); //
    vector<string> prime = {"-1", "1"};
    vector<string> generator = {"2", "3"};
    const int MaxLevel = 8;

    // Generate primes and sanitize them
    generatePrime(&prime, generator, 1, MaxLevel);
    vector<string> nP = sanitize(prime);

    // auto stop = high_resolution_clock::now();
    cout << "Primes generated: " << nP.size() << endl;
    // cout << "Time: " << duration_cast<milliseconds>(stop - start).count() << " milliseconds" << endl
    //      << endl;

    return 0;
}
