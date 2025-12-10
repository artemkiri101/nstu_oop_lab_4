#ifndef PRIMARYDISTRIBUTION_H
#define PRIMARYDISTRIBUTION_H

#include <iostream>
#include "IDistribution.h"
#include "IPersistent.h"

/**
 * Класс основного распределения
 * Реализует интерфейсы IDistribution и IPersistent
 */
class PrimaryDistribution : public IDistribution, public IPersistent {
private:
    double mu;      // параметр сдвига
    double lambda;  // параметр масштаба  
    double v;       // параметр формы

public:
    // Конструкторы
    PrimaryDistribution(double mu = 0.0, double lambda = 1.0, double v = 1.0);
    PrimaryDistribution(std::istream& in);
    
    // Геттеры
    double getMu() const;
    double getLambda() const; 
    double getV() const;
    
    // Сеттеры с проверкой корректности
    void setMu(double newMu);
    void setLambda(double newLambda);
    void setV(double newV);
    void setParameters(double newMu, double newLambda, double newV);
    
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
    
    // Статические вспомогательные методы
    static double uniformRandom();
    static double normalRandom();
};

#endif