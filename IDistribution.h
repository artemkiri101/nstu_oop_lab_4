#ifndef IDISTRIBUTION_H
#define IDISTRIBUTION_H

#include <iostream>

/**
 * Интерфейс распределения (абстрактный класс)
 * Определяет общий интерфейс для всех распределений
 */
class IDistribution {
public:
    virtual ~IDistribution() = default;
    
    // Чисто виртуальные функции
    virtual double pdf(double x) const = 0;
    virtual void moments(double* mean, double* variance, 
                        double* skewness, double* kurtosis) const = 0;
    virtual double generate() const = 0;
    
    // Виртуальная функция для вывода информации
    virtual void printInfo(std::ostream& out = std::cout) const = 0;
};

#endif