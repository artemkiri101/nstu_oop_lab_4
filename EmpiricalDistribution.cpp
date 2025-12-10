#include "EmpiricalDistribution.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <cstring>
#include <iostream>

using namespace std;

// Вспомогательная функция для вычисления количества интервалов по правилу Стёрджеса
int EmpiricalDistribution::calculateBinsSturges(int n) {
    if (n <= 1) return 1;
    return static_cast<int>(1 + 3.322 * log10(n));
}

// Конструктор из интерфейса IDistribution
EmpiricalDistribution::EmpiricalDistribution(int n, const IDistribution& dist, int k)
    : n(n > 1 ? n : throw invalid_argument("Объем выборки должен быть больше 1")),
      k(k > 1 ? k : calculateBinsSturges(n)),
      data(new double[n]),
      fr(new double[this->k]),
      x_min(0), x_max(0),
      isSorted(false)
{
    // Генерируем выборку из распределения через интерфейс
    for (int i = 0; i < n; i++) {
        data[i] = dist.generate();  // Полиморфный вызов!
    }
    
    // Находим min и max
    x_min = data[0];
    x_max = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] < x_min) x_min = data[i];
        if (data[i] > x_max) x_max = data[i];
    }
    
    calculateFrequencies();
}

// Конструктор из вектора данных
EmpiricalDistribution::EmpiricalDistribution(const vector<double>& sample, int k)
    : n(static_cast<int>(sample.size())),
      k(k > 1 ? k : calculateBinsSturges(n)),
      data(new double[n]),
      fr(new double[this->k]),
      x_min(0), x_max(0),
      isSorted(false)
{
    if (n <= 1) {
        throw invalid_argument("Объем выборки должен быть больше 1");
    }
    
    // Копируем данные
    for (int i = 0; i < n; i++) {
        data[i] = sample[i];
    }
    
    // Находим min и max
    x_min = data[0];
    x_max = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] < x_min) x_min = data[i];
        if (data[i] > x_max) x_max = data[i];
    }
    
    calculateFrequencies();
}

// Конструктор из массива данных
EmpiricalDistribution::EmpiricalDistribution(const double* sample, int sample_size, int k)
    : n(sample_size > 1 ? sample_size : throw invalid_argument("Объем выборки должен быть больше 1")),
      k(k > 1 ? k : calculateBinsSturges(n)),
      data(new double[n]),
      fr(new double[this->k]),
      x_min(0), x_max(0),
      isSorted(false)
{
    // Копируем данные
    memcpy(data, sample, n * sizeof(double));
    
    // Находим min и max
    x_min = data[0];
    x_max = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] < x_min) x_min = data[i];
        if (data[i] > x_max) x_max = data[i];
    }
    
    calculateFrequencies();
}

// Конструктор для загрузки из файла
EmpiricalDistribution::EmpiricalDistribution(istream& in) 
    : n(0), k(0), data(nullptr), fr(nullptr), x_min(0), x_max(0), isSorted(false) {
    load(in); // Используем существующую функцию load
}

// Конструктор копирования (глубокое копирование)
EmpiricalDistribution::EmpiricalDistribution(const EmpiricalDistribution& other)
    : n(other.n),
      k(other.k),
      data(new double[other.n]),
      fr(new double[other.k]),
      x_min(other.x_min),
      x_max(other.x_max),
      isSorted(other.isSorted),
      sortedData(other.sortedData)
{
    // Копируем массивы
    memcpy(data, other.data, n * sizeof(double));
    memcpy(fr, other.fr, k * sizeof(double));
}

// Оператор присваивания (глубокое копирование)
EmpiricalDistribution& EmpiricalDistribution::operator=(const EmpiricalDistribution& other) {
    if (this == &other) {
        return *this;  // Защита от самоприсваивания
    }
    
    // Освобождаем старую память
    delete[] data;
    delete[] fr;
    
    // Копируем данные
    n = other.n;
    k = other.k;
    x_min = other.x_min;
    x_max = other.x_max;
    isSorted = other.isSorted;
    sortedData = other.sortedData;
    
    // Выделяем новую память и копируем массивы
    data = new double[n];
    fr = new double[k];
    memcpy(data, other.data, n * sizeof(double));
    memcpy(fr, other.fr, k * sizeof(double));
    
    return *this;
}

// Деструктор
EmpiricalDistribution::~EmpiricalDistribution() {
    delete[] data;
    delete[] fr;
}

// Вспомогательные методы
void EmpiricalDistribution::ensureSorted() const {
    if (!isSorted) {
        sortedData.assign(data, data + n);
        sort(sortedData.begin(), sortedData.end());
        isSorted = true;
    }
}

void EmpiricalDistribution::calculateFrequencies() {
    double bin_width = (x_max - x_min) / k;
    
    // Обнуляем частоты
    for (int i = 0; i < k; i++) {
        fr[i] = 0.0;
    }
    
    // Подсчитываем частоты
    for (int i = 0; i < n; i++) {
        int bin_index = static_cast<int>((data[i] - x_min) / bin_width);
        if (bin_index >= k) bin_index = k - 1;  // Последний интервал включает правую границу
        if (bin_index >= 0 && bin_index < k) {
            fr[bin_index]++;
        }
    }
    
    // Преобразуем в относительные частоты
    for (int i = 0; i < k; i++) {
        fr[i] /= (n * bin_width);
    }
}

int EmpiricalDistribution::findBinIndex(double x) const {
    if (x < x_min || x > x_max) {
        return -1;
    }
    
    double bin_width = (x_max - x_min) / k;
    int bin_index = static_cast<int>((x - x_min) / bin_width);
    
    if (bin_index >= k) bin_index = k - 1;
    return bin_index;
}

// Основные методы распределения
double EmpiricalDistribution::pdf(double x) const {
    int bin_index = findBinIndex(x);
    if (bin_index < 0 || bin_index >= k) {
        return 0.0;
    }
    return fr[bin_index];
}

void EmpiricalDistribution::moments(double* mean, double* variance, 
                                   double* skewness, double* kurtosis) const {
    moments_empirical(data, n, mean, variance, skewness, kurtosis);
}

double EmpiricalDistribution::generate() const {
    return generate_empirical(data, n);
}

// Реализация интерфейса IDistribution: вывод информации
void EmpiricalDistribution::printInfo(ostream& out) const {
    out << "  Эмпирическое распределение:\n";
    out << "    Объем выборки: " << n << "\n";
    out << "    Количество интервалов: " << k << "\n";
    out << "    Диапазон: [" << x_min << ", " << x_max << "]\n";
    
    double mean, variance, skewness, kurtosis;
    moments(&mean, &variance, &skewness, &kurtosis);
    out << "    Среднее: " << mean << "\n";
    out << "    Дисперсия: " << variance << "\n";
    out << "    Асимметрия: " << skewness << "\n";
    out << "    Эксцесс: " << kurtosis << "\n";
}

// Реализация интерфейса IPersistent: проверка состояния
bool EmpiricalDistribution::isValid() const {
    return (n > 1) && (data != nullptr) && (fr != nullptr) && (x_min <= x_max);
}

// Методы доступа к данным
int EmpiricalDistribution::getSampleSize() const { return n; }
int EmpiricalDistribution::getBinsCount() const { return k; }
const double* EmpiricalDistribution::getData() const { return data; }
const double* EmpiricalDistribution::getFrequencies() const { return fr; }
double EmpiricalDistribution::getMin() const { return x_min; }
double EmpiricalDistribution::getMax() const { return x_max; }

// Методы персистентности
void EmpiricalDistribution::save(ostream& out) const {
    out << n << " " << k << " ";
    for (int i = 0; i < n; i++) {
        out << data[i] << " ";
    }
}

void EmpiricalDistribution::load(istream& in) {
    int new_n, new_k;
    in >> new_n >> new_k;
    
    if (in.fail()) {
        throw runtime_error("Ошибка чтения параметров эмпирического распределения");
    }
    
    if (new_n <= 1) {
        throw invalid_argument("Объем выборки должен быть больше 1");
    }
    
    // Освобождаем старую память
    delete[] data;
    delete[] fr;
    
    // Выделяем новую память
    n = new_n;
    k = new_k;
    data = new double[n];
    fr = new double[k];
    
    // Читаем данные
    for (int i = 0; i < n; i++) {
        in >> data[i];
        if (in.fail()) {
            throw runtime_error("Ошибка чтения данных выборки");
        }
    }
    
    // Пересчитываем статистики
    x_min = data[0];
    x_max = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] < x_min) x_min = data[i];
        if (data[i] > x_max) x_max = data[i];
    }
    
    calculateFrequencies();
    isSorted = false;
    sortedData.clear();
}

// Статические методы
double EmpiricalDistribution::pdf_empirical(double x, const double* sample, int sample_size) {
    if (sample_size <= 0 || sample == nullptr) {
        return 0.0;
    }
    
    // Находим min и max
    double x_min = sample[0];
    double x_max = sample[0];
    for (int i = 1; i < sample_size; i++) {
        if (sample[i] < x_min) x_min = sample[i];
        if (sample[i] > x_max) x_max = sample[i];
    }
    
    if (x < x_min || x > x_max) {
        return 0.0;
    }
    
    // Определяем количество интервалов
    int k = calculateBinsSturges(sample_size);
    double bin_width = (x_max - x_min) / k;
    
    // Подсчитываем частоты
    vector<int> counts(k, 0);
    for (int i = 0; i < sample_size; i++) {
        int bin_index = static_cast<int>((sample[i] - x_min) / bin_width);
        if (bin_index >= k) bin_index = k - 1;
        if (bin_index >= 0 && bin_index < k) {
            counts[bin_index]++;
        }
    }
    
    // Находим плотность в заданной точке
    int bin_index = static_cast<int>((x - x_min) / bin_width);
    if (bin_index >= k) bin_index = k - 1;
    
    return static_cast<double>(counts[bin_index]) / (sample_size * bin_width);
}

void EmpiricalDistribution::moments_empirical(const double* sample, int sample_size, 
                                             double* mean, double* variance, 
                                             double* skewness, double* kurtosis) {
    if (sample_size == 0 || sample == nullptr) {
        if (mean) *mean = 0;
        if (variance) *variance = 0;
        if (skewness) *skewness = 0;
        if (kurtosis) *kurtosis = 0;
        return;
    }
    
    // Выборочное среднее
    double m = 0.0;
    for (int i = 0; i < sample_size; i++) {
        m += sample[i];
    }
    m /= sample_size;
    if (mean) *mean = m;
    
    if (!variance && !skewness && !kurtosis) return;
    
    // Центральные моменты
    double mu2 = 0.0, mu3 = 0.0, mu4 = 0.0;
    for (int i = 0; i < sample_size; i++) {
        double diff = sample[i] - m;
        double diff2 = diff * diff;
        mu2 += diff2;
        mu3 += diff2 * diff;
        mu4 += diff2 * diff2;
    }
    
    mu2 /= sample_size;
    mu3 /= sample_size;
    mu4 /= sample_size;
    
    // Исправленная выборочная дисперсия
    double var_corrected = (sample_size > 1) ? (mu2 * sample_size / (sample_size - 1)) : 0.0;
    if (variance) *variance = var_corrected;
    
    // Коэффициенты асимметрии и эксцесса
    if (skewness) {
        *skewness = (mu2 > 0) ? (mu3 / pow(mu2, 1.5)) : 0.0;
    }
    
    if (kurtosis) {
        *kurtosis = (mu2 > 0) ? (mu4 / (mu2 * mu2) - 3.0) : 0.0;
    }
}

double EmpiricalDistribution::generate_empirical(const double* sample, int sample_size) {
    if (sample_size == 0 || sample == nullptr) {
        return 0.0;
    }
    int random_index = rand() % sample_size;
    return sample[random_index];
}