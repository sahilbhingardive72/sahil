#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

// Sequential Sum
long long sum(int n, vector<int>& arr){

    long long sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}

// Parallel Sum
long long sumP(int n, vector<int>& arr){

    long long sum = 0;

    #pragma omp parallel for reduction(+ : sum)
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}

// Sequential Min
int minVal(int n, vector<int>& arr){

    int min_val = arr[0];

    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }

    return min_val;
}

// Parallel Min
int minP(int n, vector<int>& arr){

    int min_val = arr[0];

#pragma omp parallel for reduction(min : min_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }

    return min_val;
}

// Sequential Max
int maxVal(int n, vector<int>& arr){

    int max_val = arr[0];

    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }

    return max_val;
}

// Parallel Max
int maxP(int n, vector<int>& arr){

    int max_val = arr[0];

#pragma omp parallel for reduction(max : max_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }

    return max_val;
}

// Sequential Average
double average(int n, vector<int>& arr)
{
    long long add = sum(n, arr);

    return (double)add / n;
}

// Parallel Average
double averageP(int n, vector<int>& arr)
{
    long long add = sumP(n, arr);

    return (double)add / n;
}

int main()
{
    int n = 1000000;

    vector<int> arr;

    for (int i = 0; i < n; i++)
    {
        arr.push_back(i);
    }

    double start, end;

    cout << "------Sequential Sum-----" << endl;
    start = omp_get_wtime();
    cout << sum(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Parallel Sum-----" << endl;
    start = omp_get_wtime();
    cout << sumP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Sequential Min-----" << endl;
    start = omp_get_wtime();
    cout << minVal(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Parallel Min-----" << endl;
    start = omp_get_wtime();
    cout << minP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Sequential Max-----" << endl;
    start = omp_get_wtime();
    cout << maxVal(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Parallel Max-----" << endl;
    start = omp_get_wtime();
    cout << maxP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Sequential Average-----" << endl;
    start = omp_get_wtime();
    cout << average(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "------Parallel Average-----" << endl;
    start = omp_get_wtime();
    cout << averageP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    return 0;
}

// Command to run code
// g++ -fopenmp filename.cpp -o filename
// ./filename