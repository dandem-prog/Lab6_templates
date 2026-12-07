#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <ctime>
#include <iomanip>

template<typename T>
size_t Count_dif_num(T *rows, size_t cols) {

	size_t counter = 0;
	for (size_t i = 0; i < cols; ++i) {
		bool alr_have = false;
		for (size_t j = 0; j < i; ++j) {
			if (rows[i] == rows[j]) {
				alr_have = true;
				break;
			}
		}
	    if (!alr_have) {
		    ++counter;
		}
	}
	return counter;

}

template<typename T>
void Sort_matrix_rows(T **mtr,int rows,int cols) {
	std::sort(mtr, mtr + rows, [cols](T* a, T* b) {
		return Count_dif_num(a, cols) > Count_dif_num(b, cols);
	});
}
template<typename T>
T** Create_mtr(int rows,int cols) {
	T** matrix = new T * [rows];
	for (int i = 0; i < rows; ++i) {
		matrix[i] = new T[cols];
	}
	return matrix;
}
template <typename T>
void Delete_mtr(T** mtr, int rows) {
	for (int i = 0; i < rows; ++i) {
		delete[] mtr[i]; 
	}
	delete[] mtr;
}
template <typename T>
void Fill_mtr_randomly(T** mtr,int rows,int cols) {

	srand(time(0));
	for (size_t i = 0; i < rows; ++i) {
		for (size_t j = 0; j < cols; ++j) {
			mtr[i][j] = rand() % 10 + 1;
		}
	}
}
template <typename T>
void Out_mtr(std::ostream& out,T** mtr,int rows,int cols) {
	for (size_t i = 0; i < rows; ++i) {
		for (size_t j = 0; j < cols; ++j) {
			out << std::setw(5) << mtr[i][j];
		}
		out << '\n' << Count_dif_num(mtr[i],cols) << '\n';
	}
	out << '\n';
}

int main() {
	int rows = 7;
	int cols = 7;
	int** mtr = Create_mtr<int>(rows, cols);
	Fill_mtr_randomly(mtr, rows, cols);
	Out_mtr(std::cout,mtr, rows, cols);
	Sort_matrix_rows(mtr, rows, cols);
	Out_mtr(std::cout,mtr, rows, cols);
	Delete_mtr(mtr, rows);
	return 0;
}