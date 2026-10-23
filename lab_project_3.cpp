#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
int main(){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int rows,cols,input;
    srand(time(NULL));
    std::cout << "Введіть кількість рядків та стовпців через пробіл: ";
    std::cin >> rows >> cols;
    if (rows <= 0 || cols <= 0){
        std::cout << "Рядків та стовпців не може бути менше/рівне 0, перезапустіть"<< std::endl;
    }
    else{
        std::cout <<"Вводити самостійно?(0-Ні,інше число - Так) " << std::endl;
        std::cin >> input;
        
            float** matrix = new float*[rows];
            for (int i = 0; i < rows; i++){
                matrix[i] = new float[cols];
                for (int j = 0; j < cols; j++){
                    if (input == 0){
                        matrix[i][j] = (rand() % 1000) / 10.0f;
                        std::cout << "Число["<<i<<"]["<<j<<"] = " << matrix[i][j] << std::endl;
                    } 
                    else{
                        std::cout << "Введіть число["<<i<<"]["<<j<<"]: ";
                        std::cin >> matrix[i][j];
                    }
                }
            }
            // float *arr = new float[rows];
            float max = 0.0f, sum = 0.0f;
            for (int i = 0; i < rows; i++){
                max = matrix[i][0];
                for (int j = 1; j < cols; j++){
                    if (matrix[i][j] > max){
                        max = matrix[i][j];
                    }
                }
                // arr[i] = max;
                // sum += arr[i];
                sum += max;
                delete[] matrix[i];
            }
            // delete[] arr;
            delete[] matrix;
            std::cout << "\nРезультат -- " << sum << std::endl;
        
    }
return 0;
}
