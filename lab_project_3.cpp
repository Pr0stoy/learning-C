#include <iostream>
#include <windows.h>
int main(){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int rows,cols;
    std::cout << "Введіть кількість рядків та стовпців через пробіл: ";
    std::cin >> rows >> cols;
    float** matrix = new float*[rows];
    for (int i = 0; i < rows; i++){
        matrix[i] = new float[cols];
        for (int j = 0; j < cols; j++){
            std::cout << "Введіть число: ";
            std::cin >> matrix[i][j];
        }
    }
    float *arr = new float[rows];
    float max = 0.0f, sum = 0.0f;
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
