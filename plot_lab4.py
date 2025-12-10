import numpy as np
import matplotlib.pyplot as plt
import glob
import os
from matplotlib.gridspec import GridSpec

def read_plot_data(filename):
    """Читает данные из файла с теоретической кривой и выборкой"""
    x = []
    y = []
    sample = []
    
    with open(filename, 'r') as f:
        lines = f.readlines()
    
    reading_sample = False
    
    for line in lines:
        line = line.strip()
        if not line:
            continue
            
        if line.startswith('# empirical_data:'):
            reading_sample = True
            continue
            
        if reading_sample:
            if line and not line.startswith('#'):
                sample.append(float(line))
        else:
            if line and not line.startswith('#'):
                parts = line.split()
                if len(parts) >= 2:
                    x.append(float(parts[0]))
                    y.append(float(parts[1]))
    
    return np.array(x), np.array(y), np.array(sample)

def get_test_description(filename):
    """Возвращает описание теста из названия файла"""
    descriptions = {
        '3.1.1': 'Стандартное распределение\nμ=0, λ=1',
        '3.1.2': 'Масштабные преобразования\nμ=0, λ=2',
        '3.1.3': 'Сдвиг-масштабные преобразования\nμ=5, λ=2',
        '3.2.1': 'Тривиальный случай смеси\nμ₁=μ₂=0, λ₁=λ₂=2, ν₁=ν₂=1.0, p=0.5',
        '3.2.2': 'Сдвиговые преобразования смеси\nμ₁=0, μ₂=2, λ₁=λ₂=1, ν₁=ν₂=1.0, p=0.75',
        '3.2.3': 'Масштабные преобразования смеси\nμ₁=μ₂=0, λ₁=1, λ₂=3, ν₁=ν₂=1.0, p=0.5',
        '3.2.4': 'Неравные параметры формы смеси\nμ₁=μ₂=0, λ₁=λ₂=1, ν₁=0.5, ν₂=2.0, p=0.5',
        '3.3.1': 'Эмпирическое распределение',
        '3.3.2': 'Бутстрэп метод'
    }
    
    for key in descriptions:
        if key in filename:
            return descriptions[key]
    
    return ''

def plot_single_test(filename, output_dir='plots_requirements'):
    """Строит один график для теста"""
    if not os.path.exists(filename):
        print(f"Файл {filename} не найден")
        return
    
    x, y, sample = read_plot_data(filename)
    
    if len(x) == 0:
        print(f"Нет данных в файле {filename}")
        return
    
    # Создаем график
    fig, ax = plt.subplots(figsize=(12, 8))
    
    # Теоретическая кривая
    ax.plot(x, y, 'b-', linewidth=2.5, label='Теоретическая плотность f(x)')
    
    # Гистограмма эмпирических данных (если есть)
    if len(sample) > 0:
        ax.hist(sample, bins=30, density=True, 
                alpha=0.5, color='orange', 
                label=f'Эмпирическое распределение (n={len(sample)})')
    
    # Настройки графика
    basename = os.path.basename(filename).replace('.txt', '')
    description = get_test_description(filename)
    
    title = f'Тест {basename}\n{description}'
    if 'theory' in filename:
        title += '\n(Теоретическая плотность)'
    elif 'empiric' in filename:
        title += '\n(Эмпирическая плотность)'
    
    ax.set_title(title, fontsize=12, fontweight='bold', pad=20)
    ax.set_xlabel('x', fontsize=10)
    ax.set_ylabel('Плотность f(x)', fontsize=10)
    ax.legend(fontsize=9, loc='best')
    ax.grid(True, alpha=0.3)
    
    # Добавляем статистику, если есть выборка
    if len(sample) > 0:
        mean = np.mean(sample)
        std = np.std(sample)
        stats_text = f'Выборка: n={len(sample)}\nСреднее: {mean:.3f}\nСт.отклонение: {std:.3f}'
        ax.text(0.02, 0.98, stats_text, transform=ax.transAxes,
                fontsize=9, verticalalignment='top',
                bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5))
    
    plt.tight_layout()
    
    # Сохраняем
    output_filename = os.path.join(output_dir, f"{basename}.png")
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    plt.close(fig)
    
    print(f"✓ {output_filename}")

def plot_comparison_3_1():
    """Специальный график для сравнения разных ν в тесте 3.1.1"""
    print("\nПостроение графиков сравнения для 3.1...")
    
    # Значения ν
    v_values = ['0.1', '0.5', '1.0', '2.0', '3.0', '5.0']
    
    for test_num in ['1', '2', '3']:
        fig, axes = plt.subplots(2, 3, figsize=(18, 10))
        axes = axes.flatten()
        
        for idx, v in enumerate(v_values):
            filename = f"plot_3.1.{test_num}_v{v}.txt"
            if not os.path.exists(filename):
                continue
            
            x, y, sample = read_plot_data(filename)
            
            if len(x) == 0:
                continue
            
            ax = axes[idx]
            ax.plot(x, y, 'b-', linewidth=2)
            
            if len(sample) > 0:
                ax.hist(sample, bins=30, density=True, alpha=0.5, color='orange')
            
            test_names = {
                '1': 'μ=0, λ=1',
                '2': 'μ=0, λ=2',
                '3': 'μ=5, λ=2'
            }
            
            ax.set_title(f'ν = {v}\n{test_names[test_num]}', fontsize=10)
            ax.set_xlabel('x')
            ax.set_ylabel('f(x)')
            ax.grid(True, alpha=0.3)
        
        # Удаляем пустые оси
        for idx in range(len(v_values), len(axes)):
            fig.delaxes(axes[idx])
        
        test_titles = {
            '1': 'Стандартное распределение (μ=0, λ=1)',
            '2': 'Масштабные преобразования (μ=0, λ=2)',
            '3': 'Сдвиг-масштабные преобразования (μ=5, λ=2)'
        }
        
        plt.suptitle(f'Тест 3.1.{test_num}: {test_titles[test_num]}\nВлияние параметра формы ν', 
                    fontsize=14, fontweight='bold')
        plt.tight_layout()
        plt.savefig(f'plots_requirements/comparison_3.1.{test_num}.png', 
                   dpi=300, bbox_inches='tight')
        plt.close()
        
        print(f"✓ plots_requirements/comparison_3.1.{test_num}.png")

def plot_comparison_3_3():
    """Специальные графики для теста 3.3"""
    print("\nПостроение графиков сравнения для 3.3...")
    
    # 3.3.1: Сравнение разных объемов выборок
    sample_sizes = [500, 2000, 10000]
    
    fig, axes = plt.subplots(2, 3, figsize=(18, 10))
    axes = axes.flatten()
    
    for idx, n in enumerate(sample_sizes):
        # Теоретическое
        theory_file = f"plot_3.3.1_theory_n{n}.txt"
        if os.path.exists(theory_file):
            x_th, y_th, _ = read_plot_data(theory_file)
            ax = axes[idx]
            ax.plot(x_th, y_th, 'b-', linewidth=2, label='Теоретическое')
            ax.set_title(f'Теоретическое (n={n})', fontsize=10)
            ax.set_xlabel('x')
            ax.set_ylabel('f(x)')
            ax.grid(True, alpha=0.3)
            ax.legend()
        
        # Эмпирическое
        empiric_file = f"plot_3.3.1_empiric_n{n}.txt"
        if os.path.exists(empiric_file):
            x_em, y_em, sample = read_plot_data(empiric_file)
            ax = axes[idx + 3]
            ax.plot(x_em, y_em, 'g-', linewidth=2, label='Эмпирическое')
            
            if len(sample) > 0:
                ax.hist(sample, bins=30, density=True, alpha=0.3, color='orange')
            
            ax.set_title(f'Эмпирическое (n={n})', fontsize=10)
            ax.set_xlabel('x')
            ax.set_ylabel('f(x)')
            ax.grid(True, alpha=0.3)
            ax.legend()
    
    plt.suptitle('Тест 3.3.1: Влияние объема выборки на точность эмпирического распределения', 
                fontsize=14, fontweight='bold')
    plt.tight_layout()
    plt.savefig('plots_requirements/comparison_3.3.1_samples.png', 
               dpi=300, bbox_inches='tight')
    plt.close()
    print("✓ plots_requirements/comparison_3.3.1_samples.png")
    
    # 3.3.2: Бутстрэп сравнение
    fig, axes = plt.subplots(1, 3, figsize=(18, 5))
    
    files = [
        ('plot_3.3.2_original_theory.txt', 'Исходное теоретическое'),
        ('plot_3.3.2_original_empiric.txt', 'Исходное эмпирическое'),
        ('plot_3.3.2_bootstrap.txt', 'Бутстрэп распределение')
    ]
    
    for idx, (filename, title) in enumerate(files):
        if os.path.exists(filename):
            x, y, sample = read_plot_data(filename)
            axes[idx].plot(x, y, 'b-', linewidth=2, label='Плотность')
            
            if len(sample) > 0:
                axes[idx].hist(sample, bins=30, density=True, alpha=0.3, color='orange')
            
            axes[idx].set_title(title, fontsize=10)
            axes[idx].set_xlabel('x')
            axes[idx].set_ylabel('f(x)')
            axes[idx].grid(True, alpha=0.3)
            axes[idx].legend()
    
    plt.suptitle('Тест 3.3.2: Бутстрэп метод\nСравнение исходного и бутстрэп распределений', 
                fontsize=14, fontweight='bold')
    plt.tight_layout()
    plt.savefig('plots_requirements/comparison_3.3.2_bootstrap.png', 
               dpi=300, bbox_inches='tight')
    plt.close()
    print("✓ plots_requirements/comparison_3.3.2_bootstrap.png")

def main():
    print("╔══════════════════════════════════════════════════════════════╗")
    print("║     ПОСТРОЕНИЕ ГРАФИКОВ ПО ТРЕБОВАНИЯМ ЛАБОРАТОРНОЙ РАБОТЫ  ║")
    print("║                    (тесты 3.1, 3.2, 3.3)                    ║")
    print("╚══════════════════════════════════════════════════════════════╝\n")
    
    # Создаем папку для графиков
    if not os.path.exists("plots_requirements"):
        os.makedirs("plots_requirements")
    
    try:
        # 1. Строим все индивидуальные графики
        print("Построение индивидуальных графиков...")
        plot_files = glob.glob("plot_*.txt")
        
        for plot_file in plot_files:
            plot_single_test(plot_file)
        
        # 2. Строим специальные сравнительные графики
        plot_comparison_3_1()
        plot_comparison_3_3()
        
        print("\n" + "="*70)
        print("ВСЕ ГРАФИКИ УСПЕШНО ПОСТРОЕНЫ!")
        print("="*70)
        
        # Подсчет файлов
        plot_files = glob.glob("plots_requirements/*.png")
        print(f"\nСоздано {len(plot_files)} графиков в папке 'plots_requirements'")
        
        print("\nКатегории графиков:")
        print("1. Тест 3.1: Основное распределение (18+ графиков)")
        print("2. Тест 3.2: Смеси распределений (4+ графиков)")
        print("3. Тест 3.3: Эмпирическое распределение (10+ графиков)")
        print("4. Сравнительные графики (4+ графиков)")
        
        print("\nДля просмотра графиков:")
        print("  ls plots_requirements/*.png")
        
    except Exception as e:
        print(f"\n✗ Ошибка при построении графиков: {e}")
        return 1
    
    return 0

if __name__ == "__main__":
    main()