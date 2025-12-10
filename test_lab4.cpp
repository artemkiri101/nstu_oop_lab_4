#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <iomanip>
#include <cmath>           // Добавил для fabs
#include <limits>          // Добавил для numeric_limits
#include "PrimaryDistribution.h"
#include "MixtureDistribution.h"
#include "EmpiricalDistribution.h"
#include "IDistribution.h"
#include "IPersistent.h"

using namespace std;

// Вспомогательная функция для форматированного вывода
void printHeader(const string& title) {
    cout << "\n" << string(60, '=') << "\n";
    cout << "    " << title << "\n";
    cout << string(60, '=') << "\n";
}

void printSubHeader(const string& title) {
    cout << "\n" << string(40, '-') << "\n";
    cout << title << "\n";
    cout << string(40, '-') << "\n";
}

// Тест 1: Демонстрация позднего связывания
void test_late_binding() {
    printHeader("ТЕСТ 1: ПОЗДНЕЕ СВЯЗЫВАНИЕ (POLYMORPHISM)");
    
    // Создаем объекты разных классов
    PrimaryDistribution prim(2.0, 1.5, 0.8);
    PrimaryDistribution prim2(0.0, 1.0, 1.0);
    
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture(prim, prim2, 0.4);
    
    EmpiricalDistribution empiric(200, prim, 15);
    
    // Массив указателей на интерфейс IDistribution
    const IDistribution* distributions[] = {&prim, &mixture, &empiric};
    const string names[] = {"Основное", "Смесь", "Эмпирическое"};
    
    for (int i = 0; i < 3; i++) {
        printSubHeader(names[i] + " распределение");
        
        // Полиморфные вызовы через интерфейс
        cout << "1. Плотность в точке x=1.0: ";
        cout << fixed << setprecision(6) << distributions[i]->pdf(1.0) << endl;
        
        double mean, variance, skewness, kurtosis;
        distributions[i]->moments(&mean, &variance, &skewness, &kurtosis);
        cout << "2. Математическое ожидание: " << mean << endl;
        cout << "3. Дисперсия: " << variance << endl;
        
        cout << "4. Генерация 3 значений: ";
        for (int j = 0; j < 3; j++) {
            cout << distributions[j]->generate() << " ";
        }
        cout << endl;
        
        cout << "5. Информация об объекте:\n";
        distributions[i]->printInfo();
    }
    
    cout << "\n✓ Позднее связывание успешно продемонстрировано!\n";
    cout << "  Один интерфейс - множество реализаций.\n";
}

// Тест 2: Зависимость от интерфейса
void test_interface_dependency() {
    printHeader("ТЕСТ 2: ЗАВИСИМОСТЬ ОТ ИНТЕРФЕЙСА");
    
    PrimaryDistribution prim(0.0, 1.0, 1.0);
    PrimaryDistribution prim2(3.0, 2.0, 0.8);
    
    // Создаем смесь
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture(prim, prim2, 0.6);
    
    // Создаем первое эмпирическое распределение
    EmpiricalDistribution empiric1(100, prim, 10);
    
    cout << "1. Создание эмпирического распределения из основного:\n";
    cout << "   EmpiricalDistribution emp1(100, prim, 10);\n";
    cout << "   ✓ Успешно создано! Объем выборки: " << empiric1.getSampleSize() << endl;
    
    cout << "\n2. Создание эмпирического распределения из смеси:\n";
    EmpiricalDistribution empiric2(150, mixture, 15);
    cout << "   EmpiricalDistribution emp2(150, mixture, 15);\n";
    cout << "   ✓ Успешно создано! Объем выборки: " << empiric2.getSampleSize() << endl;
    
    cout << "\n3. Создание эмпирического распределения из другого эмпирического (бутстрэп):\n";
    EmpiricalDistribution empiric3(200, empiric1, 20);
    cout << "   EmpiricalDistribution emp3(200, empiric1, 20);\n";
    cout << "   ✓ Успешно создано! Объем выборки: " << empiric3.getSampleSize() << endl;
    
    cout << "\n✓ Зависимость от интерфейса успешно продемонстрирована!\n";
    cout << "  Один конструктор принимает любой объект, реализующий IDistribution.\n";
}

// Тест 3: Глубокая смесь (многоуровневая)
void test_deep_mixture() {
    printHeader("ТЕСТ 3: ГЛУБОКАЯ СМЕСЬ РАСПРЕДЕЛЕНИЙ");
    
    // Создаем 4 основных распределения
    PrimaryDistribution prim1(0.0, 1.0, 1.0);
    PrimaryDistribution prim2(2.0, 1.5, 0.8);
    PrimaryDistribution prim3(5.0, 2.0, 2.0);
    PrimaryDistribution prim4(-2.0, 1.0, 1.5);
    
    cout << "Шаг 1: Создаем 4 основных распределения:\n";
    cout << "  prim1: μ=0, λ=1, ν=1\n";
    cout << "  prim2: μ=2, λ=1.5, ν=0.8\n";
    cout << "  prim3: μ=5, λ=2, ν=2\n";
    cout << "  prim4: μ=-2, λ=1, ν=1.5\n";
    
    // Создаем две простые смеси
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture1(prim1, prim2, 0.5);
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture2(prim3, prim4, 0.3);
    
    cout << "\nШаг 2: Создаем две простые смеси:\n";
    cout << "  mixture1 = Mixture(prim1, prim2, p=0.5)\n";
    cout << "  mixture2 = Mixture(prim3, prim4, p=0.3)\n";
    
    // Создаем глубокую смесь из смесей
    MixtureDistribution<MixtureDistribution<PrimaryDistribution, PrimaryDistribution>,
                        MixtureDistribution<PrimaryDistribution, PrimaryDistribution>>
        deepMixture(mixture1, mixture2, 0.5);
    
    cout << "\nШаг 3: Создаем глубокую смесь:\n";
    cout << "  deepMixture = Mixture(mixture1, mixture2, p=0.5)\n";
    cout << "  ✓ Глубокая смесь успешно создана!\n";
    
    // Тестируем глубокую смесь
    printSubHeader("Тестирование глубокой смеси");
    
    cout << "1. Плотность в точке x=2.0: ";
    cout << fixed << setprecision(6) << deepMixture.pdf(2.0) << endl;
    
    double mean, variance, skewness, kurtosis;
    deepMixture.moments(&mean, &variance, &skewness, &kurtosis);
    cout << "2. Математическое ожидание: " << mean << endl;
    cout << "3. Дисперсия: " << variance << endl;
    cout << "4. Асимметрия: " << skewness << endl;
    cout << "5. Эксцесс: " << kurtosis << endl;
    
    cout << "\n6. Генерация 5 значений: ";
    for (int i = 0; i < 5; i++) {
        cout << deepMixture.generate() << " ";
    }
    cout << endl;
    
    // Создаем эмпирическое распределение из глубокой смеси
    printSubHeader("Эмпирическое распределение из глубокой смеси");
    EmpiricalDistribution empiricDeep(1000, deepMixture, 25);
    
    double empMean, empVar, empSkew, empKurt;
    empiricDeep.moments(&empMean, &empVar, &empSkew, &empKurt);
    
    cout << "Эмпирические моменты (n=1000):\n";
    cout << "  Среднее: " << empMean << " (теоретическое: " << mean << ")\n";
    cout << "  Дисперсия: " << empVar << " (теоретическое: " << variance << ")\n";
    
    if (mean != 0) {
        cout << "  Относительная ошибка среднего: " << fabs((empMean - mean)/mean)*100 << "%\n";
    } else {
        cout << "  Абсолютная ошибка среднего: " << fabs(empMean) << "\n";
    }
    
    cout << "\n✓ Глубокая смесь успешно протестирована!\n";
    cout << "  Шаблоны позволяют создавать сложные иерархии распределений.\n";
}

// Тест 4: Персистентность через интерфейс
void test_persistence_interface() {
    printHeader("ТЕСТ 4: ПЕРСИСТЕНТНОСТЬ ЧЕРЕЗ ИНТЕРФЕЙС");
    
    // Создаем объекты разных типов
    PrimaryDistribution prim(1.5, 2.0, 1.2);
    PrimaryDistribution prim1(0.0, 1.0, 1.0);
    PrimaryDistribution prim2(4.0, 2.5, 0.7);
    
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture(prim1, prim2, 0.4);
    
    EmpiricalDistribution empiric(200, prim, 15);
    
    cout << "1. Созданы объекты трех типов:\n";
    cout << "   - PrimaryDistribution (основное)\n";
    cout << "   - MixtureDistribution (смесь)\n";
    cout << "   - EmpiricalDistribution (эмпирическое)\n";
    
    // Сохраняем все объекты через интерфейс IPersistent
    printSubHeader("Сохранение объектов");
    
    ofstream outFile("persistence_lab4.txt");
    if (!outFile) {
        cerr << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    
    const IPersistent* objects[] = {&prim, &mixture, &empiric};
    const string objNames[] = {"Основное", "Смесь", "Эмпирическое"};
    
    for (int i = 0; i < 3; i++) {
        objects[i]->save(outFile);
        outFile << endl;
        cout << "   ✓ " << objNames[i] << " распределение сохранено\n";
    }
    
    outFile.close();
    cout << "\n   Все объекты сохранены в файл 'persistence_lab4.txt'\n";
    
    // Загружаем объекты
    printSubHeader("Загрузка объектов");
    
    ifstream inFile("persistence_lab4.txt");
    if (!inFile) {
        cerr << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    
    // Создаем новые объекты для загрузки
    PrimaryDistribution loadedPrim;
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        loadedMixture(prim1, prim2, 0.5); // временные параметры
    EmpiricalDistribution loadedEmpiric(10, prim, 2); // временные параметры
    
    IPersistent* loadedObjects[] = {&loadedPrim, &loadedMixture, &loadedEmpiric};
    
    try {
        for (int i = 0; i < 3; i++) {
            loadedObjects[i]->load(inFile);
            inFile.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   ✓ " << objNames[i] << " распределение загружено\n";
        }
        
        inFile.close();
        
        // Проверяем корректность загрузки
        printSubHeader("Проверка загруженных объектов");
        
        cout << "Основное распределение:\n";
        cout << "  Оригинал: μ=" << prim.getMu() << ", λ=" << prim.getLambda() 
             << ", ν=" << prim.getV() << endl;
        cout << "  Загружено: μ=" << loadedPrim.getMu() << ", λ=" << loadedPrim.getLambda() 
             << ", ν=" << loadedPrim.getV() << endl;
        cout << "  ✓ Параметры совпадают: " 
             << (prim.getMu() == loadedPrim.getMu() && 
                 prim.getLambda() == loadedPrim.getLambda() && 
                 prim.getV() == loadedPrim.getV() ? "ДА" : "НЕТ") << endl;
        
        cout << "\nСмесь распределений:\n";
        cout << "  Оригинал: p=" << mixture.getProbability() << endl;
        cout << "  Загружено: p=" << loadedMixture.getProbability() << endl;
        cout << "  ✓ Параметр совпадает: " 
             << (mixture.getProbability() == loadedMixture.getProbability() ? "ДА" : "НЕТ") << endl;
        
        cout << "\nЭмпирическое распределение:\n";
        cout << "  Оригинал: объем выборки=" << empiric.getSampleSize() << endl;
        cout << "  Загружено: объем выборки=" << loadedEmpiric.getSampleSize() << endl;
        cout << "  ✓ Объемы совпадают: " 
             << (empiric.getSampleSize() == loadedEmpiric.getSampleSize() ? "ДА" : "НЕТ") << endl;
        
    } catch (const exception& e) {
        cerr << "Ошибка при загрузке: " << e.what() << endl;
        inFile.close();
        return;
    }
    
    cout << "\n✓ Персистентность через интерфейс успешно продемонстрирована!\n";
    cout << "  Единый интерфейс для сохранения/загрузки разных типов объектов.\n";
}

// Тест 5: Параметрический полиморфизм (шаблоны)
void test_parametric_polymorphism() {
    printHeader("ТЕСТ 5: ПАРАМЕТРИЧЕСКИЙ ПОЛИМОРФИЗМ (ШАБЛОНЫ)");
    
    cout << "1. Создание смеси основных распределений:\n";
    PrimaryDistribution prim1(0.0, 1.0, 1.0);
    PrimaryDistribution prim2(3.0, 2.0, 1.5);
    MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
        mixture1(prim1, prim2, 0.6);
    cout << "   Mixture<PrimaryDistribution, PrimaryDistribution> mixture1;\n";
    cout << "   ✓ Создана успешно\n";
    
    cout << "\n2. Создание смеси, где первый компонент - смесь, второй - основное:\n";
    PrimaryDistribution prim3(5.0, 1.5, 0.8);
    MixtureDistribution<MixtureDistribution<PrimaryDistribution, PrimaryDistribution>,
                        PrimaryDistribution>
        mixture2(mixture1, prim3, 0.3);
    cout << "   Mixture<Mixture<Primary, Primary>, Primary> mixture2;\n";
    cout << "   ✓ Создана успешно\n";
    
    cout << "\n3. Создание смеси двух эмпирических распределений:\n";
    EmpiricalDistribution empiric1(100, prim1, 10);
    EmpiricalDistribution empiric2(100, prim2, 10);
    MixtureDistribution<EmpiricalDistribution, EmpiricalDistribution>
        mixture3(empiric1, empiric2, 0.5);
    cout << "   Mixture<EmpiricalDistribution, EmpiricalDistribution> mixture3;\n";
    cout << "   ✓ Создана успешно\n";
    
    // Демонстрируем работу всех смесей
    printSubHeader("Демонстрация работы смесей");
    
    cout << "Смесь 1 (Primary + Primary):\n";
    cout << "  Плотность в x=1.5: " << mixture1.pdf(1.5) << endl;
    
    cout << "\nСмесь 2 (Mixture + Primary):\n";
    cout << "  Плотность в x=2.0: " << mixture2.pdf(2.0) << endl;
    
    cout << "\nСмесь 3 (Empirical + Empirical):\n";
    cout << "  Плотность в x=1.0: " << mixture3.pdf(1.0) << endl;
    
    cout << "\n✓ Параметрический полиморфизм успешно продемонстрирован!\n";
    cout << "  Шаблоны позволяют создавать смеси любых распределений.\n";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║           ЛАБОРАТОРНАЯ РАБОТА №4 - ОТНОШЕНИЯ МЕЖДУ КЛАССАМИ  ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n";
    
    try {
        test_late_binding();
        test_interface_dependency();
        test_deep_mixture();
        test_persistence_interface();
        test_parametric_polymorphism();
        
        cout << "\n" << string(70, '=') << "\n";
        cout << "   ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!\n";
        cout << string(70, '=') << "\n";
        
        cout << "\nКраткие итоги:\n";
        cout << "1. ✓ Реализованы интерфейсы IDistribution и IPersistent\n";
        cout << "2. ✓ Демонстрирован механизм позднего связывания\n";
        cout << "3. ✓ Реализована зависимость от интерфейса\n";
        cout << "4. ✓ Создан шаблонный класс смеси распределений\n";
        cout << "5. ✓ Показана возможность создания глубоких смесей\n";
        cout << "6. ✓ Обеспечена персистентность через интерфейс\n";
        
    } catch (const exception& e) {
        cerr << "\n✗ Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}