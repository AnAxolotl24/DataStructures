#include <iostream>

class Matrix{
    private:
        int* mat;
        unsigned int row;
        unsigned int column;
    
    public:

        Matrix(unsigned int init_row, unsigned int init_column){
            row = init_row;
            column = init_column;
            mat = new int[row*column];
            for(unsigned int i = 0; i < row*column; ++i){
                mat[i] = 0;
            }
        }

        ~Matrix(){
            delete[] mat;
        }

        void set_at(unsigned int x, unsigned int y, int value){
            mat[y + x * column] = value;
        }

        int get(unsigned int x, unsigned int y){
            return mat[y + x*column];
        }

        void clear(){
            for(unsigned int i = 0; i < row * column; ++i){
                mat[i] = 0;
            }
        }

        void identity(){
            for(unsigned int i = 0; i < column; ++i){
                for(unsigned int j = 0; j < row; ++j){
                    mat[j + i * column] = (i==j);
                }
            }
        }

        int trace(){
            if(row != column){
                std::cout << "Trace is undefined for rectangular matrix\n";
                return -1;
            }
            int acc = 0;
            for(unsigned int i = 0; i < row; ++i){
                acc += mat[i + i*row];
            }
            return acc;
        }

        Matrix operator+(const Matrix& other) const{
            if((row != other.row) || (column != other.column)){
                std::cout << "Error : cannot add, matrix have different dimensions\n";
                exit(EXIT_FAILURE);
            }
            Matrix res(row, column);
            for(unsigned int i = 0; i < row * column; ++i){
                res.mat[i] = other.mat[i] + mat[i];
            }
            return res;
        }

        Matrix& operator+=(const Matrix& other){
            if((row != other.row) || (column != other.column)){
                std::cout << "Error : cannot add, matrix have different dimensions\n";
                exit(EXIT_FAILURE);
            }
            for(unsigned int i = 0; i < row * column; ++i){
                mat[i] += other.mat[i];
            }
            return *this;
        }

        Matrix operator-(const Matrix& other) const{
            if((row != other.row) || (column != other.column)){
                std::cout << "Error : cannot substract, matrix have different dimensions\n";
                exit(EXIT_FAILURE);
            }
            Matrix res(row, column);
            for(unsigned int i = 0; i < row * column; ++i){
                res.mat[i] = mat[i] - other.mat[i];
            }
            return res;
        }

        Matrix& operator-=(const Matrix& other){
            if((row != other.row) || (column != other.column)){
                std::cout << "Error : cannot substract, matrix have different dimensions\n";
                exit(EXIT_FAILURE);
            }
            for(unsigned int i = 0; i < row * column; ++i){
                mat[i] -= other.mat[i];
            }
            return *this;
        }

        void display(){
            for(unsigned int i = 0; i < row; ++i){
                std::cout << "|";
                for(unsigned int j = 0; j < column - 1; ++j){
                    std::cout << mat[j + i*column] << " ";
                }
                std::cout << get(i, column - 1);
                std::cout << "|";
                std::cout << "\n";
            }
        }

};


int main(void){
    Matrix test(3, 3);
    test.clear();
    test.display();
    return 0;
}