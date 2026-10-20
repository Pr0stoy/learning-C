#include <iostream>
#include <windows.h>
int main(){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int rows,cols;
    std::cout << "Введіть кількість рядків та стовпців через пробів: ";
    std::cin >> rows >> cols;
    int** matrix = new int*[rows];
    for (int i = 0; i < rows; i++){
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++){
            std::cout << "Введіть число: ";
            std::cin >> matrix[i][j];
        }
    }
    int *arr = new int[rows];
    int max = 0, sum = 0;
    for (int i = 0; i < rows; i++){
        max = matrix[i][0];
        for (int j = 1; j < cols; j++){
            if (matrix[i][j] > max){
                max = matrix[i][j];
            }
        }
        arr[i] = max;
        sum += arr[i];
        delete[] matrix[i];
    }
    delete[] arr;
    delete[] matrix;
    std::cout << "\nРезультат -- " << sum << std::endl;
    return 0;
}
