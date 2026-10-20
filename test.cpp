#include <iostream>
int ** createMatrix(int rows, int cols){
    int **matrix = new int*[rows];
    for (int i = 0; i < rows; i++){
        matrix[i] = new int[cols];
    }
    return matrix;
}
void fillMatrix(int **matrix,int rows,int cols){
    int num;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
        std::cout << "type number" << std::endl;
        std::cin >> num;
        matrix[i][j] = num;
        }
    }
}
int main(){
    int rows,cols;
    std::cout << "type number of rows" << std::endl;
    std::cin >> rows;
    std::cout << "type number of cols" << std::endl;
    std::cin >> cols;
    createMatrix(rows,cols);
    int ** matrix = createMatrix(rows,cols);
    fillMatrix(matrix,rows,cols);
    for (int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            std::cout << " " << matrix[i][j];
        }
        std::cout << " " << std::endl;
        delete[] matrix[i];
    }
    delete[] matrix;
    return 0;
}