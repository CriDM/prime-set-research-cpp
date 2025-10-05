// DELLA MONICA CRISTIAN  - MAT 0512119031

#include <iostream>
#include <vector>  // Add this line to include the vector class
#include <utility> // Add this line to include the pair class
#include <fstream> // Add this line to include the file stream class
using namespace std;

const int DIM = 800;

// bool isPrime(int n) // eratosthenes sieve algorithm
// {
//     if (n <= 1)
//     {
//         return false;
//     }
//     for (int i = 2; i * i <= n; i++)
//     {
//         if (n % i == 0)
//         {
//             return false;
//         }
//     }
//     return true;
// }

bool findInAMatrix(int a[][DIM], int n)
{
    for (int i = 1; i < DIM; i++)
    {
        for (int j = 1; j < DIM; j++)
        {
            if (a[i][j] == n)
            {
                return true;
            }
        }
    }
    return false;
}

// matici di tipo b verifico solo la parte triangolare superiore
bool findInBMatrix(int a[][DIM], int n)
{
    for (int i = 1; i < DIM; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            if (a[i][j] == n)
            {
                return true;
            }
        }
    }
    return false;
}

bool isTwinsPrime(int numA, int numB, int a[][DIM], int b1[][DIM], int b2[][DIM])
{

    return !findInAMatrix(a, numA) && !findInBMatrix(b1, numB) && !findInBMatrix(b2, numB);
}

int main()
{

    ofstream output;
    output.open("twins.txt");

    int a[DIM][DIM], b1[DIM][DIM], b2[DIM][DIM];

    // make selection rule
    //! selection rule not enough for all prime numbers

    for (int i = 1; i < DIM; i++)
    {
        for (int j = 1; j < DIM; j++)
        {
            a[i][j] = (6 * i - 1) * (6 * j + 1);
            b1[i][j] = (6 * i - 1) * (6 * j - 1);
            b2[i][j] = (6 * i + 1) * (6 * j + 1);
        }
    }

    vector<int> prime; // Vector with the set of prime numbers

    // Create a vector of integers

    // 23995 is the firs number that is not prime using the selection rule generted by the matrix a and b with the dimension DIM = 800
    vector<pair<int, int>> twins = {
        make_pair(3, 5),
    };
    for (int i = 1; 6 * i + 1 < 23995; i++)
    {
        int numA = 6 * i - 1;
        int numB = 6 * i + 1;

        if (isTwinsPrime(numA, numB, a, b1, b2))
        {
            twins.push_back(make_pair(numA, numB));
        };
    }

    /*
        Check if the numbers are prime and write the output to a file
        for (int i = 0; i < v.size(); i++)
        {
            output << v[i] << " ";
            if (!isPrime(v[i]))
            {
                output << " Error ";
            }
            output << endl;
        }
    */

    // Write the output to a file
    output << "Twins prime numbers: \n";
    for (int i = 0; i < twins.size(); i++)
    {
        output << "( " << twins[i].first << " , " << twins[i].second << " )\n";
    }

    output.close();

    return 0;
}
