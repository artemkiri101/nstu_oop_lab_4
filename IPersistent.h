#ifndef IPERSISTENT_H
#define IPERSISTENT_H

#include <iostream>

/**
 * Интерфейс персистентного объекта
 * Определяет операции сохранения и загрузки
 */
class IPersistent {
public:
    virtual ~IPersistent() = default;
    
    // Чисто виртуальные функции
    virtual void save(std::ostream& out) const = 0;
    virtual void load(std::istream& in) = 0;
    
    // Виртуальная функция для проверки состояния
    virtual bool isValid() const = 0;
};

#endif