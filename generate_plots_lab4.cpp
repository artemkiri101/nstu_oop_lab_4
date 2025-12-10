#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include "PrimaryDistribution.h"
#include "MixtureDistribution.h"
#include "EmpiricalDistribution.h"

using namespace std;

// Структура для хранения данных графика
struct PlotData {
    vector<double> x_values;
    vector<double> y_theoretical;
    vector<double> sample_data;
    string title;
    string filename;
};

// Генерация равномерной сетки
vector<double> generate_x_range(double x_min, double x_max, int points) {
    vector<double> x(points);
    for (int i = 0; i < points; i++) {
        x[i] = x_min + (x_max - x_min) * i / (points - 1);
    }
    return x;
}

// Сохранение данных в файл
void save_plot_data(const PlotData& data, bool has_sample = true) {
    ofstream file(data.filename);
    if (!file) {
        cerr << "Ошибка открытия файла " << data.filename << endl;
        return;
    }
    
    file << "# " << data.title << endl;
    file << "# points_count: " << data.x_values.size() << endl;
    if (has_sample) {
        file << "# empirical_size: " << data.sample_data.size() << endl;
    }
    file << "# columns: x_theoretical y_theoretical" << endl;
    
    for (size_t i = 0; i < data.x_values.size(); i++) {
        file << fixed << setprecision(6) << data.x_values[i] << " " 
             << data.y_theoretical[i] << endl;
    }
    
    if (has_sample && !data.sample_data.empty()) {
        file << "# empirical_data:" << endl;
        for (size_t i = 0; i < data.sample_data.size(); i++) {
            file << data.sample_data[i] << endl;
        }
    }
    
    file.close();
    cout << "✓ " << data.filename << endl;
}

// 3.1. Основное распределение
void test_3_1_basic_distribution() {
    cout << "\n=== 3.1. ОСНОВНОЕ РАСПРЕДЕЛЕНИЕ ===" << endl;
    
    // Значения v из таблицы (вариант 5)
    vector<double> v_values = {0.1, 0.5, 1.0, 2.0, 3.0, 5.0};
    
    // 3.1.1: Стандартное распределение (u=0, λ=1)
    cout << "\n3.1.1: Стандартное распределение (μ=0, λ=1)" << endl;
    for (double v : v_values) {
        PrimaryDistribution dist(0.0, 1.0, v);
        
        // Генерация выборки
        vector<double> sample(1000);
        for (int i = 0; i < 1000; i++) {
            sample[i] = dist.generate();
        }
        
        // Подготовка данных
        PlotData data;
        data.x_values = generate_x_range(-8, 8, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.1.1: Стандартное распределение μ=0, λ=1, ν=" + to_string(v);
        data.filename = "plot_3.1.1_v" + to_string(v).substr(0, 3) + ".txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = dist.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
    
    // 3.1.2: Масштабные преобразования (u=0, λ=2)
    cout << "\n3.1.2: Масштабные преобразования (μ=0, λ=2)" << endl;
    for (double v : v_values) {
        PrimaryDistribution dist(0.0, 2.0, v);
        
        vector<double> sample(1000);
        for (int i = 0; i < 1000; i++) {
            sample[i] = dist.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-12, 12, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.1.2: Масштабные преобразования μ=0, λ=2, ν=" + to_string(v);
        data.filename = "plot_3.1.2_v" + to_string(v).substr(0, 3) + ".txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = dist.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
    
    // 3.1.3: Сдвиг-масштабные преобразования (u=5, λ=2)
    cout << "\n3.1.3: Сдвиг-масштабные преобразования (μ=5, λ=2)" << endl;
    for (double v : v_values) {
        PrimaryDistribution dist(5.0, 2.0, v);
        
        vector<double> sample(1000);
        for (int i = 0; i < 1000; i++) {
            sample[i] = dist.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-3, 13, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.1.3: Сдвиг-масштабные преобразования μ=5, λ=2, ν=" + to_string(v);
        data.filename = "plot_3.1.3_v" + to_string(v).substr(0, 3) + ".txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = dist.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
}

// 3.2. Смеси распределений
void test_3_2_mixture_distribution() {
    cout << "\n=== 3.2. СМЕСИ РАСПРЕДЕЛЕНИЙ ===" << endl;
    
    // 3.2.1: Тривиальный случай (μ1=μ2=0, λ1=λ2=2, v1=v2=1.0, p=0.5)
    cout << "\n3.2.1: Тривиальный случай" << endl;
    {
        PrimaryDistribution dist1(0.0, 2.0, 1.0);
        PrimaryDistribution dist2(0.0, 2.0, 1.0);
        MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
            mixture(dist1, dist2, 0.5);
        
        vector<double> sample(5000);
        for (int i = 0; i < 5000; i++) {
            sample[i] = mixture.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-8, 8, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.2.1: Тривиальный случай μ₁=μ₂=0, λ₁=λ₂=2, ν₁=ν₂=1.0, p=0.5";
        data.filename = "plot_3.2.1.txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = mixture.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
    
    // 3.2.2: Сдвиговые преобразования (μ1=0, μ2=2, λ1=λ2=1, v1=v2=1.0, p=0.75)
    cout << "\n3.2.2: Сдвиговые преобразования" << endl;
    {
        PrimaryDistribution dist1(0.0, 1.0, 1.0);
        PrimaryDistribution dist2(2.0, 1.0, 1.0);
        MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
            mixture(dist1, dist2, 0.75);
        
        vector<double> sample(5000);
        for (int i = 0; i < 5000; i++) {
            sample[i] = mixture.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-4, 6, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.2.2: Сдвиговые преобразования μ₁=0, μ₂=2, λ₁=λ₂=1, ν₁=ν₂=1.0, p=0.75";
        data.filename = "plot_3.2.2.txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = mixture.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
    
    // 3.2.3: Масштабные преобразования (μ1=μ2=0, λ1=1, λ2=3, v1=v2=1.0, p=0.5)
    cout << "\n3.2.3: Масштабные преобразования" << endl;
    {
        PrimaryDistribution dist1(0.0, 1.0, 1.0);
        PrimaryDistribution dist2(0.0, 3.0, 1.0);
        MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
            mixture(dist1, dist2, 0.5);
        
        vector<double> sample(5000);
        for (int i = 0; i < 5000; i++) {
            sample[i] = mixture.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-12, 12, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.2.3: Масштабные преобразования μ₁=μ₂=0, λ₁=1, λ₂=3, ν₁=ν₂=1.0, p=0.5";
        data.filename = "plot_3.2.3.txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = mixture.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
    
    // 3.2.4: Неравные параметры формы (μ1=μ2=0, λ1=λ2=1, v1=0.5, v2=2.0, p=0.5)
    cout << "\n3.2.4: Неравные параметры формы" << endl;
    {
        PrimaryDistribution dist1(0.0, 1.0, 0.5);
        PrimaryDistribution dist2(0.0, 1.0, 2.0);
        MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
            mixture(dist1, dist2, 0.5);
        
        vector<double> sample(5000);
        for (int i = 0; i < 5000; i++) {
            sample[i] = mixture.generate();
        }
        
        PlotData data;
        data.x_values = generate_x_range(-8, 8, 200);
        data.y_theoretical.resize(data.x_values.size());
        data.sample_data = sample;
        data.title = "3.2.4: Неравные параметры формы μ₁=μ₂=0, λ₁=λ₂=1, ν₁=0.5, ν₂=2.0, p=0.5";
        data.filename = "plot_3.2.4.txt";
        
        for (size_t i = 0; i < data.x_values.size(); i++) {
            data.y_theoretical[i] = mixture.pdf(data.x_values[i]);
        }
        
        save_plot_data(data);
    }
}

// 3.3. Эмпирическое распределение
void test_3_3_empirical_distribution() {
    cout << "\n=== 3.3. ЭМПИРИЧЕСКОЕ РАСПРЕДЕЛЕНИЕ ===" << endl;
    
    // 3.3.1: Нестандартное основное распределение (μ=2, λ=1.5, ν=0.8)
    cout << "\n3.3.1: Эмпирическое из нестандартного основного распределения" << endl;
    {
        PrimaryDistribution dist(2.0, 1.5, 0.8);
        
        // Разные объемы выборок
        vector<int> sample_sizes = {500, 2000, 10000};
        
        for (int n : sample_sizes) {
            // Генерация выборки
            vector<double> sample(n);
            for (int i = 0; i < n; i++) {
                sample[i] = dist.generate();
            }
            
            // Создание эмпирического распределения
            EmpiricalDistribution empiric(sample, 20);
            
            PlotData data_theory;
            data_theory.x_values = generate_x_range(-2, 6, 200);
            data_theory.y_theoretical.resize(data_theory.x_values.size());
            data_theory.title = "3.3.1: Теоретическое распределение μ=2, λ=1.5, ν=0.8";
            data_theory.filename = "plot_3.3.1_theory_n" + to_string(n) + ".txt";
            
            for (size_t i = 0; i < data_theory.x_values.size(); i++) {
                data_theory.y_theoretical[i] = dist.pdf(data_theory.x_values[i]);
            }
            
            PlotData data_empiric;
            data_empiric.x_values = generate_x_range(-2, 6, 200);
            data_empiric.y_theoretical.resize(data_empiric.x_values.size());
            data_empiric.sample_data = sample;
            data_empiric.title = "3.3.1: Эмпирическое распределение n=" + to_string(n) + ", μ=2, λ=1.5, ν=0.8";
            data_empiric.filename = "plot_3.3.1_empiric_n" + to_string(n) + ".txt";
            
            for (size_t i = 0; i < data_empiric.x_values.size(); i++) {
                data_empiric.y_theoretical[i] = empiric.pdf(data_empiric.x_values[i]);
            }
            
            save_plot_data(data_theory, false);
            save_plot_data(data_empiric);
            
            // Вывод моментов для сравнения
            double theory_mean, theory_var, theory_skew, theory_kurt;
            double empiric_mean, empiric_var, empiric_skew, empiric_kurt;
            
            dist.moments(&theory_mean, &theory_var, &theory_skew, &theory_kurt);
            empiric.moments(&empiric_mean, &empiric_var, &empiric_skew, &empiric_kurt);
            
            cout << "\nn = " << n << ":" << endl;
            cout << "  Теоретическое: M=" << theory_mean << ", D=" << theory_var << endl;
            cout << "  Эмпирическое:  M=" << empiric_mean << ", D=" << empiric_var << endl;
            cout << "  Относительная ошибка: " 
                 << fabs((empiric_mean - theory_mean)/theory_mean)*100 << "%" << endl;
        }
    }
    
    // 3.3.1: Для смеси распределений
    cout << "\n3.3.1: Эмпирическое из смеси распределений" << endl;
    {
        PrimaryDistribution dist1(0.0, 1.0, 1.0);
        PrimaryDistribution dist2(3.0, 2.0, 0.8);
        MixtureDistribution<PrimaryDistribution, PrimaryDistribution> 
            mixture(dist1, dist2, 0.6);
        
        vector<int> sample_sizes = {1000, 5000};
        
        for (int n : sample_sizes) {
            vector<double> sample(n);
            for (int i = 0; i < n; i++) {
                sample[i] = mixture.generate();
            }
            
            EmpiricalDistribution empiric(sample, 25);
            
            PlotData data_theory;
            data_theory.x_values = generate_x_range(-4, 8, 200);
            data_theory.y_theoretical.resize(data_theory.x_values.size());
            data_theory.title = "3.3.1: Теоретическая смесь μ₁=0, μ₂=3, λ₁=1, λ₂=2, ν₁=1, ν₂=0.8, p=0.6";
            data_theory.filename = "plot_3.3.1_mixture_theory_n" + to_string(n) + ".txt";
            
            for (size_t i = 0; i < data_theory.x_values.size(); i++) {
                data_theory.y_theoretical[i] = mixture.pdf(data_theory.x_values[i]);
            }
            
            PlotData data_empiric;
            data_empiric.x_values = generate_x_range(-4, 8, 200);
            data_empiric.y_theoretical.resize(data_empiric.x_values.size());
            data_empiric.sample_data = sample;
            data_empiric.title = "3.3.1: Эмпирическое из смеси n=" + to_string(n);
            data_empiric.filename = "plot_3.3.1_mixture_empiric_n" + to_string(n) + ".txt";
            
            for (size_t i = 0; i < data_empiric.x_values.size(); i++) {
                data_empiric.y_theoretical[i] = empiric.pdf(data_empiric.x_values[i]);
            }
            
            save_plot_data(data_theory, false);
            save_plot_data(data_empiric);
        }
    }
    
    // 3.3.2: Бутстрэп метод
    cout << "\n3.3.2: Бутстрэп метод" << endl;
    {
        PrimaryDistribution dist(0.0, 1.0, 1.0);
        
        // Исходная выборка
        const int N = 1000;
        vector<double> original_sample(N);
        for (int i = 0; i < N; i++) {
            original_sample[i] = dist.generate();
        }
        
        EmpiricalDistribution original_empiric(original_sample, 15);
        
        // Бутстрэп выборка
        vector<double> bootstrap_sample(N);
        for (int i = 0; i < N; i++) {
            bootstrap_sample[i] = original_empiric.generate();
        }
        
        EmpiricalDistribution bootstrap_empiric(bootstrap_sample, 15);
        
        // Сохранение исходного распределения
        PlotData data_original_theory;
        data_original_theory.x_values = generate_x_range(-4, 4, 200);
        data_original_theory.y_theoretical.resize(data_original_theory.x_values.size());
        data_original_theory.title = "3.3.2: Исходное теоретическое распределение μ=0, λ=1, ν=1";
        data_original_theory.filename = "plot_3.3.2_original_theory.txt";
        
        for (size_t i = 0; i < data_original_theory.x_values.size(); i++) {
            data_original_theory.y_theoretical[i] = dist.pdf(data_original_theory.x_values[i]);
        }
        
        PlotData data_original_empiric;
        data_original_empiric.x_values = generate_x_range(-4, 4, 200);
        data_original_empiric.y_theoretical.resize(data_original_empiric.x_values.size());
        data_original_empiric.sample_data = original_sample;
        data_original_empiric.title = "3.3.2: Исходное эмпирическое распределение n=1000";
        data_original_empiric.filename = "plot_3.3.2_original_empiric.txt";
        
        for (size_t i = 0; i < data_original_empiric.x_values.size(); i++) {
            data_original_empiric.y_theoretical[i] = original_empiric.pdf(data_original_empiric.x_values[i]);
        }
        
        PlotData data_bootstrap;
        data_bootstrap.x_values = generate_x_range(-4, 4, 200);
        data_bootstrap.y_theoretical.resize(data_bootstrap.x_values.size());
        data_bootstrap.sample_data = bootstrap_sample;
        data_bootstrap.title = "3.3.2: Бутстрэп распределение n=1000";
        data_bootstrap.filename = "plot_3.3.2_bootstrap.txt";
        
        for (size_t i = 0; i < data_bootstrap.x_values.size(); i++) {
            data_bootstrap.y_theoretical[i] = bootstrap_empiric.pdf(data_bootstrap.x_values[i]);
        }
        
        save_plot_data(data_original_theory, false);
        save_plot_data(data_original_empiric);
        save_plot_data(data_bootstrap);
        
        // Сравнение моментов
        double theory_mean, theory_var, theory_skew, theory_kurt;
        double orig_mean, orig_var, orig_skew, orig_kurt;
        double boot_mean, boot_var, boot_skew, boot_kurt;
        
        dist.moments(&theory_mean, &theory_var, &theory_skew, &theory_kurt);
        original_empiric.moments(&orig_mean, &orig_var, &orig_skew, &orig_kurt);
        bootstrap_empiric.moments(&boot_mean, &boot_var, &boot_skew, &boot_kurt);
        
        cout << "\nСравнение моментов для бутстрэпа:" << endl;
        cout << "  Теоретическое: M=" << theory_mean << ", D=" << theory_var << endl;
        cout << "  Исходное эмпирическое: M=" << orig_mean << ", D=" << orig_var << endl;
        cout << "  Бутстрэп: M=" << boot_mean << ", D=" << boot_var << endl;
        cout << "  Разница исходное-бутстрэп: ΔM=" << fabs(orig_mean - boot_mean) 
             << ", ΔD=" << fabs(orig_var - boot_var) << endl;
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║     ГЕНЕРАЦИЯ ГРАФИКОВ ПО ТРЕБОВАНИЯМ ЛАБОРАТОРНОЙ РАБОТЫ   ║\n";
    cout << "║                   (с использованием интерфейсов и шаблонов) ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
    
    // Создаем все тесты
    test_3_1_basic_distribution();
    test_3_2_mixture_distribution();
    test_3_3_empirical_distribution();
    
    cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║           ВСЕ ДАННЫЕ УСПЕШНО СГЕНЕРИРОВАНЫ!                  ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
    
    cout << "Сгенерированные файлы:\n";
    cout << "• plot_3.1.*.txt - Основное распределение (6×3=18 файлов)\n";
    cout << "• plot_3.2.*.txt - Смеси распределений (4 файла)\n";
    cout << "• plot_3.3.*.txt - Эмпирическое распределение (10+ файлов)\n\n";
    
    cout << "Для построения графиков запустите:\n";
    cout << "python plot_all_requirements.py\n";
    
    return 0;
}