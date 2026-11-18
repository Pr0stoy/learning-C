#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
bool create_arr(int n, float* arr){
    int choice;
    std::cout << "Вводити масив самостійно?(1 - так, все інше - ні) ";
    std::cin >> choice;
    if (choice == 1){
        for (int i = 0; i < n;i++){
        std::cout << "Введіть " <<i+1<<"-й елемент масиву: "<< std::endl;
        std::cin >> arr[i];
        }
    }
    else{
        for (int i = 0; i < n ;i++){
            arr[i] = (rand() % 1000) / 10.0f;
        }
    }
    return true;
}
bool show_arr(int n, float* arr){
    std::cout<< "Вивід масиву:" <<std::endl;
    for (int i = 0; i < n; i++){
        std::cout << arr[i]<< " ";
    }
    return true;
}
bool findMinIter(int n, float* arr, int* resultIndexIter){
    if (n == 1 || arr[0]<arr[1]){   
        *resultIndexIter = 0;
        return true;
    }
    else{
        for (int i = 1; i < n-1; i++){
            if(arr[i] < arr[i-1] && arr[i] < arr[i+1]){
                *resultIndexIter = i;
                return true;
            }
        }
    }
    if(arr[n-1] < arr[n-2]){
        *resultIndexIter = n-1;
        return true;
    }
    return false;
}
bool findMinRec(int n, float* arr, int* resultIndexRec, int i=0){
    if(i >=n){
        return false;
    }
    if (i == 0 && (n == 1 || arr[0]<arr[1])){   
        *resultIndexRec = 0;
        return true;
    }
    if(i == n-1 && arr[i]<arr[i-1]){
        *resultIndexRec = i;
        return true;
    }
    if(i > 0 && i < n-1 && arr[i]<arr[i-1] && arr[i]<arr[i+1]){ 
        *resultIndexRec = i;
        return true;
    }
    return findMinRec(n,arr,resultIndexRec,i+1);
}
int main(){    
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand(time(NULL));
    int n,resultIndexIter=-1,resultIndexRec=-1;
    std::cout<<"Введіть довжину масиву ";
    std::cin >> n;
    if (n<=0){
        std::cout<<"Неправильно введені дані, перезапустіть"<<std::endl;
    }
    else{
        float *arr = new float[n];
        create_arr(n,arr);
        show_arr(n,arr);
        if (findMinIter(n, arr, &resultIndexIter)) {
            std::cout << "\nПерший локальний мінімум на індексі(Ітеративно): " << resultIndexIter << " (значення: " << arr[resultIndexIter] << ")" << "(номер в масиві:" << resultIndexIter+1 << ")" << std::endl;
        } else {
            std::cout << "\n(Ітеративно)Локального мінімуму не знайдено" << std::endl;
        }
        if (findMinRec(n, arr, &resultIndexRec)) {
            std::cout << "Перший локальний мінімум на індексі(Рекурсивно): " << resultIndexRec << " (значення: " << arr[resultIndexRec] << ")"  << "(номер в масиві:" << resultIndexRec+1 << ")" << std::endl;
        } else {
            std::cout << "(Рекурсивно)Локального мінімуму не знайдено" << std::endl;
        }
        delete[] arr;
        }
    return 0;
}