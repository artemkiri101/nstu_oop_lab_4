# Makefile для лабораторной работы №4
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I. -lgsl -lgslcblas -lm
TARGET = lab4_test
PLOT_GENERATOR = generate_plots

# Основные исходные файлы
SRCS = test_lab4.cpp PrimaryDistribution.cpp EmpiricalDistribution.cpp
PLOT_SRCS = generate_plots_lab4.cpp PrimaryDistribution.cpp EmpiricalDistribution.cpp
OBJS = $(SRCS:.cpp=.o)
PLOT_OBJS = $(PLOT_SRCS:.cpp=.o)

# Заголовочные файлы
HEADERS = PrimaryDistribution.h MixtureDistribution.h EmpiricalDistribution.h \
          IDistribution.h IPersistent.h

all: $(TARGET) $(PLOT_GENERATOR)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lgsl -lgslcblas -lm

$(PLOT_GENERATOR): $(PLOT_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lgsl -lgslcblas -lm

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

plots: $(PLOT_GENERATOR)
	./$(PLOT_GENERATOR)
	python plot_lab4.py

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(PLOT_OBJS) $(TARGET) $(PLOT_GENERATOR) \
	      plot_*.txt persistence_lab4.txt
	rm -rf plots_lab4

clean-plots:
	rm -f plot_*.txt
	rm -rf plots_lab4

.PHONY: all run plots clean clean-plots