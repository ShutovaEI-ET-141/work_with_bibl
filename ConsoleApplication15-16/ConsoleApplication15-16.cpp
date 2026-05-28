#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <string_view>
#include <cctype>
#include <map>
#include <chrono>
#include <fstream>
#include <Eigen/Dense>
#include <opencv2/opencv.hpp>

using namespace std;

// Задание 1. Работа с STL – 2 балла

// Простые задачи

vector<int> sortVector(vector<int> v)
{
    sort(v.begin(), v.end());
    return v;
}

vector<int> reverseVector(vector<int> v)
{
    reverse(v.begin(), v.end());
    return v;
}

int sum(vector<int> arr)
{
    return accumulate(arr.begin(), arr.end(), 0);
}

int findFrequency(vector<int> arr, int x)
{
    return count(arr.begin(), arr.end(), x);
}

// Преобразование десятичных чисел в римские

string toRoman(int num)
{
    vector<pair<int, string>> romanMap = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };

    string result;
    for (const auto& pair : romanMap)
    {
        while (num >= pair.first)
        {
            result += pair.second;
            num -= pair.first;
        }
    }
    return result;
}

// Проверка ISBN-10 с поддержкой дефисов

bool validate_isbn_10(string_view isbn)
{
    string clean;
    for (char c : isbn)
    {
        if (isdigit(c))
        {
            clean += c;
        }
        else if (c == 'X' || c == 'x')
        {
            clean += 'X';
        }
    }

    if (clean.size() != 10) return false;

    int sum = 0;
    for (size_t i = 0; i < 10; ++i)
    {
        int digit;
        if (clean[i] == 'X' || clean[i] == 'x')
        {
            if (i != 9) return false;
            digit = 10;
        }
        else
        {
            digit = clean[i] - '0';
        }
        sum += digit * (10 - static_cast<int>(i));
    }

    return (sum % 11) == 0;
}

// Задание 2. Работа с библиотекой Eigen – 2 балла

// Задача 1: Умножение больших матриц 500x500

void compareMatrixMultiplication()
{
    const int SIZE = 500;

    Eigen::MatrixXd A = Eigen::MatrixXd::Random(SIZE, SIZE);
    Eigen::MatrixXd B = Eigen::MatrixXd::Random(SIZE, SIZE);
    Eigen::MatrixXd C(SIZE, SIZE);

    auto start = chrono::high_resolution_clock::now();
    C = A * B;
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;

    cout << "Умножение матриц " << SIZE << "x" << SIZE << " через Eigen: " << duration.count() << " секунд" << endl;
}

// Задача 3: Скалярное произведение и евклидова норма

void dotProductAndNorm()
{
    const int N = 1000;

    Eigen::VectorXd x = Eigen::VectorXd::Random(N);
    Eigen::VectorXd y = Eigen::VectorXd::Random(N);

    auto start = chrono::high_resolution_clock::now();
    double dot = x.dot(y);
    double norm = x.norm();
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;

    cout << "Скалярное произведение: " << dot << endl;
    cout << "Евклидова норма вектора x: " << norm << endl;
    cout << "Время выполнения: " << duration.count() << " секунд" << endl;

    double manual_dot = 0;
    double manual_norm_sq = 0;
    for (int i = 0; i < N; i++)
    {
        manual_dot += x[i] * y[i];
        manual_norm_sq += x[i] * x[i];
    }
    double manual_norm = sqrt(manual_norm_sq);

    cout << "Ручное вычисление скалярного произведения: " << manual_dot << endl;
    cout << "Ручное вычисление евклидовой нормы: " << manual_norm << endl;
}

// Задача 4: Евклидова норма матрицы

void matrixNorm()
{
    Eigen::MatrixXd A = Eigen::MatrixXd::Random(4, 4);

    cout << "Матрица A:" << endl << A << endl;

    double norm = A.norm();
    cout << "Евклидова норма матрицы: " << norm << endl;
}

// Задача 5: Транспонирование матрицы

void transposeMatrix()
{
    Eigen::MatrixXd A = Eigen::MatrixXd::Random(3, 4);

    cout << "Исходная матрица A:" << endl << A << endl;

    Eigen::MatrixXd AT = A.transpose();

    cout << "Транспонированная матрица A^T:" << endl << AT << endl;
}

// Задача 6: Обратная матрица

void inverseMatrix()
{
    Eigen::Matrix3d A;
    A << 4, 7, 2,
        3, 5, 1,
        1, 2, 3;

    cout << "Исходная матрица A:" << endl << A << endl;
    cout << "Определитель: " << A.determinant() << endl;

    if (A.determinant() != 0)
    {
        Eigen::Matrix3d A_inv = A.inverse();
        cout << "Обратная матрица A^-1:" << endl << A_inv << endl;

        Eigen::Matrix3d I = A * A_inv;
        cout << "Проверка A * A^-1:" << endl << I << endl;
    }
    else
    {
        cout << "Матрица необратима" << endl;
    }
}

// Задание 3. Работа с библиотекой OpenCV – 1 балл

void opencvExample()
{
    cout << endl << "Задание 3. Работа с библиотекой OpenCV" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Версия OpenCV: " << CV_VERSION << endl;

    string imagePath = "C:\\Users\\Лиза\\source\\repos\\ConsoleApplication15-16\\x64\\Debug\\test_image.jpg";

    cv::Mat image = cv::imread(imagePath);

    if (image.empty())
    {
        cerr << "Ошибка: не удалось загрузить изображение" << endl;
        cerr << "Искали файл: " << imagePath << endl;
        cerr << "\nПроверьте, что файл существует и называется правильно" << endl;
        cerr << "Поддерживаемые форматы: .jpg, .jpeg, .png, .bmp" << endl;
        return;
    }

    cout << "Изображение загружено. Размер: " << image.cols << "x" << image.rows << endl;

    cv::namedWindow("Исходное изображение", cv::WINDOW_NORMAL);
    cv::namedWindow("Обработанное изображение", cv::WINDOW_NORMAL);

    cv::Mat grayImage;
    cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
    cout << "Конвертировано в оттенки серого" << endl;

    cv::Mat blurredImage;
    cv::GaussianBlur(grayImage, blurredImage, cv::Size(5, 5), 0);
    cout << "Применено размытие по Гауссу" << endl;

    cv::imshow("Исходное изображение", image);
    cv::imshow("Обработанное изображение", blurredImage);

    cv::imwrite("gray_image.jpg", grayImage);
    cv::imwrite("blurred_image.jpg", blurredImage);
    cout << "Результаты сохранены в файлы: gray_image.jpg, blurred_image.jpg" << endl;

    cout << "\nНажмите любую клавишу для закрытия окон..." << endl;
    cv::waitKey(0);

    cv::destroyAllWindows();
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Задание 1. Работа с STL" << endl;
    cout << "-----------------------" << endl;

    vector<int> arr = { 5, 2, 8, 1, 9, 3, 7, 4, 6 };

    cout << "Исходный вектор: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    vector<int> sorted = sortVector(arr);
    cout << "Отсортированный вектор: ";
    for (int x : sorted) cout << x << " ";
    cout << endl;

    vector<int> reversed = reverseVector(sorted);
    cout << "В обратном порядке: ";
    for (int x : reversed) cout << x << " ";
    cout << endl;

    cout << "Сумма элементов: " << sum(arr) << endl;
    cout << "Частота числа 5: " << findFrequency(arr, 5) << endl;

    cout << endl << "Римские числа:" << endl;
    cout << "42 = " << toRoman(42) << endl;
    cout << "1994 = " << toRoman(1994) << endl;

    cout << endl << "Проверка ISBN:" << endl;
    cout << "0306406152: " << (validate_isbn_10("0306406152") ? "верный" : "неверный") << endl;
    cout << "3-16-148410-0: " << (validate_isbn_10("3-16-148410-0") ? "верный" : "неверный") << endl;

    cout << endl << "Задание 2. Работа с библиотекой Eigen" << endl;
    cout << "----------------------------------------" << endl;

    compareMatrixMultiplication();
    cout << endl;
    dotProductAndNorm();
    cout << endl;
    matrixNorm();
    cout << endl;
    transposeMatrix();
    cout << endl;
    inverseMatrix();

    opencvExample();

    return 0;
}