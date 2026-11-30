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

        void display(){
            for(unsigned int i = 0; i < row; ++i){
                std::cout << "|";
                for(unsigned int j = 0; j < column - 1; ++j){
                    std::cout << get(i, j) << " ";
                }
                std::cout << get(i, column - 1);
                std::cout << "|";
                std::cout << "\n";
            }
        }

        
};


int main(void){
    Matrix test(3, 3);
    test.set_at(0, 0, 1);
    test.set_at(1, 1, 1);
    test.set_at(2, 2, 1);
    test.display();
    std::cout << "Hello world!" << std::endl;
    return 0;
}