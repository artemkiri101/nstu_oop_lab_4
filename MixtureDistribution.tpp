#ifndef MIXTUREDISTRIBUTION_H
#define MIXTUREDISTRIBUTION_H

#include "IDistribution.h"
#include "IPersistent.h"
#include <iostream>
#include <type_traits>
#include <cmath>  // Добавил для std::pow
#include <stdexcept>  // Добавил для исключений

/**
 * Шаблонный класс смеси распределений
 * Реализует интерфейсы IDistribution и IPersistent
 * Параметризован типами распределений
 */
template<class Distribution1, class Distribution2>
class MixtureDistribution : public IDistribution, public IPersistent {
private:
    double p;  // параметр смеси (0 <= p <= 1)
    Distribution1 dist1;  // первое распределение
    Distribution2 dist2;  // второе распределение

public:
    // Конструкторы
    MixtureDistribution(const Distribution1& d1, const Distribution2& d2, double p = 0.5);
    MixtureDistribution(std::istream& in);
    
    // Методы доступа к компонентам
    Distribution1& component1();
    const Distribution1& component1() const;
    Distribution2& component2();
    const Distribution2& component2() const;
    double getProbability() const;
    void setProbability(double newP);
    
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
};

// Включаем реализацию шаблона (вместо отдельного .tpp файла)
// Реализация шаблонов должна быть в заголовочном файле

// Конструктор с инициализаторами
template<class Distribution1, class Distribution2>
MixtureDistribution<Distribution1, Distribution2>::MixtureDistribution(
    const Distribution1& d1, const Distribution2& d2, double p)
    : p((p >= 0 && p <= 1) ? p : throw std::invalid_argument("Вероятность p должна быть в диапазоне [0, 1]")),
      dist1(d1),
      dist2(d2)
{
    static_assert(std::is_base_of<IDistribution, Distribution1>::value,
                 "Distribution1 должен наследоваться от IDistribution");
    static_assert(std::is_base_of<IDistribution, Distribution2>::value,
                 "Distribution2 должен наследоваться от IDistribution");
}

// Конструктор из потока
template<class Distribution1, class Distribution2>
MixtureDistribution<Distribution1, Distribution2>::MixtureDistribution(std::istream& in) {
    load(in);
}

// Методы доступа к компонентам
template<class Distribution1, class Distribution2>
Distribution1& MixtureDistribution<Distribution1, Distribution2>::component1() {
    return dist1;
}

template<class Distribution1, class Distribution2>
const Distribution1& MixtureDistribution<Distribution1, Distribution2>::component1() const {
    return dist1;
}

template<class Distribution1, class Distribution2>
Distribution2& MixtureDistribution<Distribution1, Distribution2>::component2() {
    return dist2;
}

template<class Distribution1, class Distribution2>
const Distribution2& MixtureDistribution<Distribution1, Distribution2>::component2() const {
    return dist2;
}

template<class Distribution1, class Distribution2>
double MixtureDistribution<Distribution1, Distribution2>::getProbability() const {
    return p;
}

template<class Distribution1, class Distribution2>
void MixtureDistribution<Distribution1, Distribution2>::setProbability(double newP) {
    if (newP < 0 || newP > 1) {
        throw std::invalid_argument("Вероятность p должна быть в диапазоне [0, 1]");
    }
    p = newP;
}

// Реализация интерфейса IDistribution
template<class Distribution1, class Distribution2>
double MixtureDistribution<Distribution1, Distribution2>::pdf(double x) const {
    return p * dist1.pdf(x) + (1.0 - p) * dist2.pdf(x);
}

template<class Distribution1, class Distribution2>
void MixtureDistribution<Distribution1, Distribution2>::moments(
    double* mean, double* variance, double* skewness, double* kurtosis) const {
    
    // Моменты первого распределения
    double m1, v1, s1, k1;
    dist1.moments(&m1, &v1, &s1, &k1);
    
    // Моменты второго распределения
    double m2, v2, s2, k2;
    dist2.moments(&m2, &v2, &s2, &k2);
    
    // Математическое ожидание смеси
    if (mean) {
        *mean = p * m1 + (1.0 - p) * m2;
    }
    
    // Дисперсия смеси
    if (variance) {
        double mean_mix = p * m1 + (1.0 - p) * m2;
        *variance = p * (v1 + m1 * m1) + (1.0 - p) * (v2 + m2 * m2) - mean_mix * mean_mix;
    }
    
    // Асимметрия и эксцесс
    if (skewness || kurtosis) {
        double mean_mix = p * m1 + (1.0 - p) * m2;
        double variance_mix = p * (v1 + m1 * m1) + (1.0 - p) * (v2 + m2 * m2) - mean_mix * mean_mix;
        
        if (variance_mix > 0) {
            // Центральные моменты третьего и четвертого порядка
            double mu3_1 = s1 * std::pow(v1, 1.5) + 3 * m1 * v1 + m1 * m1 * m1;
            double mu4_1 = (k1 + 3) * v1 * v1 + 4 * m1 * s1 * std::pow(v1, 1.5) + 6 * m1 * m1 * v1 + m1 * m1 * m1 * m1;
            
            double mu3_2 = s2 * std::pow(v2, 1.5) + 3 * m2 * v2 + m2 * m2 * m2;
            double mu4_2 = (k2 + 3) * v2 * v2 + 4 * m2 * s2 * std::pow(v2, 1.5) + 6 * m2 * m2 * v2 + m2 * m2 * m2 * m2;
            
            double mu3_mix = p * mu3_1 + (1.0 - p) * mu3_2;
            double mu4_mix = p * mu4_1 + (1.0 - p) * mu4_2;
            
            if (skewness) {
                *skewness = (mu3_mix - 3 * mean_mix * variance_mix - mean_mix * mean_mix * mean_mix) 
                           / std::pow(variance_mix, 1.5);
            }
            
            if (kurtosis) {
                *kurtosis = (mu4_mix - 4 * mean_mix * mu3_mix + 6 * mean_mix * mean_mix * variance_mix 
                            + 3 * mean_mix * mean_mix * mean_mix * mean_mix) 
                           / (variance_mix * variance_mix) - 3;
            }
        } else {
            if (skewness) *skewness = 0;
            if (kurtosis) *kurtosis = 0;
        }
    }
}

template<class Distribution1, class Distribution2>
double MixtureDistribution<Distribution1, Distribution2>::generate() const {
    // С вероятностью p генерируем из первого распределения, иначе - из второго
    static auto uniform = []() { return (double)rand() / RAND_MAX; };
    
    double u = uniform();
    if (u < p) {
        return dist1.generate();
    } else {
        return dist2.generate();
    }
}

template<class Distribution1, class Distribution2>
void MixtureDistribution<Distribution1, Distribution2>::printInfo(std::ostream& out) const {
    out << "Смесь распределений:\n";
    out << "  Параметр смеси p = " << p << "\n";
    out << "  Компонент 1:\n";
    dist1.printInfo(out);
    out << "  Компонент 2:\n";
    dist2.printInfo(out);
}

// Реализация интерфейса IPersistent
template<class Distribution1, class Distribution2>
void MixtureDistribution<Distribution1, Distribution2>::save(std::ostream& out) const {
    out << p << " ";
    dist1.save(out);
    out << " ";
    dist2.save(out);
}

template<class Distribution1, class Distribution2>
void MixtureDistribution<Distribution1, Distribution2>::load(std::istream& in) {
    double newP;
    in >> newP;
    
    if (in.fail()) {
        throw std::runtime_error("Ошибка чтения параметра смеси из файла");
    }
    
    if (newP < 0 || newP > 1) {
        throw std::invalid_argument("Вероятность p должна быть в диапазоне [0, 1]");
    }
    
    p = newP;
    dist1.load(in);
    dist2.load(in);
}

template<class Distribution1, class Distribution2>
bool MixtureDistribution<Distribution1, Distribution2>::isValid() const {
    return (p >= 0 && p <= 1) && dist1.isValid() && dist2.isValid();
}

#endif // MIXTUREDISTRIBUTION_H