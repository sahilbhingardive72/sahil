#include <iostream>
#include <omp.h>
#include <vector>
#include <cstdlib>
using namespace std;

//1. SEQUENTIAL BUBBLE SORT
void bubbleSort(int n,vector<int>&arr){
	
	for(int i=1; i<n ; i++ ){//<---- for round 1 to n-1
		
		for(int j= 0; j<n-i ;j++){//<----process element till (n-i) th index
			
			if(arr[j]>arr[j+1]){
				swap(arr[j],arr[j+1]);
			}
		}
	}
}	

//2. PARALLEL BUBBLE SORT
void bubbleSortP(int n,vector<int>&arr){

    for(int i = 1; i < n; i++){

        #pragma omp parallel for
        for(int j = 0; j < n - i; j += 2){

            if(arr[j] > arr[j + 1]){
                swap(arr[j], arr[j + 1]);
            }
        }

        #pragma omp parallel for
        for(int j = 1; j < n - i; j += 2){

            if(arr[j] > arr[j + 1]){
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// 3. MERGE FUNCTION
void merge(vector<int> &arr, int s, int e){

    int mid = s + (e - s) / 2;

    int len1 = mid - s + 1;
    int len2 = e - mid;

    vector<int> first(len1);
    vector<int> second(len2);

    int k = s;

    for(int i = 0; i < len1; i++){
        first[i] = arr[k++];
    }

    k = mid + 1;

    for(int i = 0; i < len2; i++){
        second[i] = arr[k++];
    }

    int i = 0;
    int j = 0;

    k = s;

    while(i < len1 && j < len2){

        if(first[i] < second[j]){
            arr[k++] = first[i++];
        }
        else{
            arr[k++] = second[j++];
        }
    }

    while(i < len1){
        arr[k++] = first[i++];
    }

    while(j < len2){
        arr[k++] = second[j++];
    }
}

// 4. SEQUENTIAL MERGE SORT
void mergeSort(vector<int> &arr, int s, int e){

    if(s >= e){
        return;
    }

    int mid = s + (e - s) / 2;

    mergeSort(arr, s, mid);

    mergeSort(arr, mid + 1, e);

    merge(arr, s, e);
}

// 5. PARALLEL MERGE SORT
void mergeSortP(vector<int> &arr, int s, int e){

    if(s >= e){
        return;
    }

    int mid = s + (e - s) / 2;

    #pragma omp task shared(arr)
    mergeSortP(arr, s, mid);

    #pragma omp task shared(arr)
    mergeSortP(arr, mid + 1, e);

    #pragma omp taskwait
    merge(arr, s, e);
}

int main(){

    int n = 15000;
    vector<int> arr1;
    vector<int> arr2;
    vector<int> arr3;
    vector<int> arr4;

    for (int i = 0; i < n; i++){

        int num = rand() % 100000;

        arr1.push_back(num);
        arr2.push_back(num);
        arr3.push_back(num);
        arr4.push_back(num);
    }

    double start = 0;
    double end = 0;

    cout << "-------------------Seq Bubble Sort---------------" << endl;

    start = omp_get_wtime();
    bubbleSort(n, arr1);
    end = omp_get_wtime();

    cout << end - start << endl;

    cout << "-------------------Parallel Bubble Sort---------------" << endl;

    start = omp_get_wtime();
    bubbleSortP(n, arr2);
    end = omp_get_wtime();

    cout << end - start << endl;

    cout << "-------------------Seq Merge Sort---------------" << endl;

    start = omp_get_wtime();
    mergeSort(arr3, 0, n - 1);
    end = omp_get_wtime();

    cout << end - start << endl;
    cout << "-------------------Parallel Merge Sort---------------" << endl;

    start = omp_get_wtime();
    mergeSortP(arr4, 0, n - 1);
    end = omp_get_wtime();

    cout << end - start << endl;
    return 0;
}

// Command to run code
// g++ -fopenmp filename.cpp -o filename
// ./filename