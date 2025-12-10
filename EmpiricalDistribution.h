#ifndef EMPIRICALDISTRIBUTION_H
#define EMPIRICALDISTRIBUTION_H

#include "IDistribution.h"
#include "IPersistent.h"
#include <vector>
#include <iostream>

class EmpiricalDistribution : public IDistribution, public IPersistent {
private:
    int n;              // объем выборки
    int k;              // количество интервалов
    double* data;       // массив данных (динамический)
    double* fr;         // массив относительных частот (динамический)
    double x_min;       // минимальное значение выборки
    double x_max;       // максимальное значение выборки
    mutable bool isSorted;  // флаг отсортированности данных
    mutable std::vector<double> sortedData; // отсортированная копия для оптимизации

    // Вспомогательные методы
    void ensureSorted() const;
    void calculateFrequencies();
    int findBinIndex(double x) const;

public:
    // Конструктор, зависящий от интерфейса IDistribution
    EmpiricalDistribution(int n, const IDistribution& dist, int k = 1);
    
    // Конструктор из массива данных
    EmpiricalDistribution(const std::vector<double>& sample, int k = 1);
    EmpiricalDistribution(const double* sample, int sample_size, int k = 1);
    
    // Конструктор для загрузки из файла
    EmpiricalDistribution(std::istream& in);
    
    // Конструктор копирования (глубокое копирование)
    EmpiricalDistribution(const EmpiricalDistribution& other);
    
    // Оператор присваивания (глубокое копирование)
    EmpiricalDistribution& operator=(const EmpiricalDistribution& other);
    
    // Деструктор
    ~EmpiricalDistribution();
    
    // Реализация интерфейса IDistribution
    double pdf(double x) const override;
    void moments(double* mean, double* variance, 
                double* skewness, double* kurtosis) const override;
    double generate() const override;
    void printInfo(std::ostream& out = std::cout) const override;
    
    // Реализация интерфейса IPersistent
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    bool isValid() const override;
    
    // Методы доступа к данным
    int getSampleSize() const;
    int getBinsCount() const;
    const double* getData() const;
    const double* getFrequencies() const;
    double getMin() const;
    double getMax() const;
    
    // Статические вспомогательные методы
    static double pdf_empirical(double x, const double* sample, int sample_size);
    static void moments_empirical(const double* sample, int sample_size, 
                                 double* mean, double* variance, 
                                 double* skewness, double* kurtosis);
    static double generate_empirical(const double* sample, int sample_size);
    
    // Статический метод для вычисления количества интервалов по правилу Стёрджеса
    static int calculateBinsSturges(int n);
};

#endif