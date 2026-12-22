# Лабораторная работа №17

**Студент:** Черников Роман Сергеевич  
**Группа:** ПИЖ-6-о-25-1  
**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 14  
**Уровень:** Продвинутый

---

## Цель работы

1. Завершить разработку проекта, начатого в ЛР23
2. Реализовать методы, использующие изученные алгоритмы и
структуры данных
3. Освоить сериализацию (сохранение и загрузку данных в
файл)
4. Освоить механизм обработки исключительных ситуаций (trycatch-throw)
5. Создать пользовательский интерфейс (меню) для
взаимодействия с системой
6. Защитить разработанный проект

## Код программы

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <limits>

//БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС 
class Apartment {
protected:
    std::string address;
    double price;
    double area;
    int floor;
public:
    Apartment() : address(""), price(0), area(0), floor(0) {}
    Apartment(const std::string& a, double p, double ar, int f)
        : address(a), price(p), area(ar), floor(f) {}
    virtual ~Apartment() = default;

    std::string getAddress() const { return address; }
    double getPrice() const { return price; }
    double getArea() const { return area; }
    int getFloor() const { return floor; }

    void setPrice(double p) {
        if (p <= 0) throw std::out_of_range("Цена должна быть > 0");
        price = p;
    }
    void setArea(double a) {
        if (a <= 0) throw std::out_of_range("Площадь должна быть > 0");
        area = a;
    }

    // Чисто виртуальные методы
    virtual int getRooms() const = 0;
    virtual std::string getType() const = 0;
    virtual void printInfo() const = 0;

    // Виртуальный метод с реализацией по умолчанию
    virtual bool isLuxury() const { return price > 10000000; } // > 10 млн

    // Сериализация
    virtual void saveToFile(std::ofstream& out) const = 0;
    virtual void loadFromFile(std::ifstream& in) = 0;
};

//ПРОИЗВОДНЫЕ КЛАССЫ 
class OneRoom : public Apartment {
public:
    OneRoom() : Apartment() {}
    OneRoom(const std::string& a, double p, double ar, int f) : Apartment(a, p, ar, f) {}
    int getRooms() const override { return 1; }
    std::string getType() const override { return "1-комн."; }
    void printInfo() const override {
        std::cout << "=== " << getType() << " ===\nАдрес: " << address
                  << "\nЦена: " << price << "\nПлощадь: " << area
                  << "\nЭтаж: " << floor << "\n";
    }
    void saveToFile(std::ofstream& out) const override {
        out << "1Room\n" << address << "\n" << price << "\n" << area << "\n" << floor << "\n";
    }
    void loadFromFile(std::ifstream& in) override {
        std::getline(in, address);
        in >> price >> area >> floor; in.ignore();
    }
};

class TwoRoom : public Apartment {
public:
    TwoRoom() : Apartment() {}
    TwoRoom(const std::string& a, double p, double ar, int f) : Apartment(a, p, ar, f) {}
    int getRooms() const override { return 2; }
    std::string getType() const override { return "2-комн."; }
    void printInfo() const override {
        std::cout << "=== " << getType() << " ===\nАдрес: " << address
                  << "\nЦена: " << price << "\nПлощадь: " << area
                  << "\nЭтаж: " << floor << "\n";
    }
    void saveToFile(std::ofstream& out) const override {
        out << "2Room\n" << address << "\n" << price << "\n" << area << "\n" << floor << "\n";
    }
    void loadFromFile(std::ifstream& in) override {
        std::getline(in, address);
        in >> price >> area >> floor; in.ignore();
    }
};

class ThreeRoom : public Apartment {
public:
    ThreeRoom() : Apartment() {}
    ThreeRoom(const std::string& a, double p, double ar, int f) : Apartment(a, p, ar, f) {}
    int getRooms() const override { return 3; }
    std::string getType() const override { return "3-комн."; }
    void printInfo() const override {
        std::cout << "=== " << getType() << " ===\nАдрес: " << address
                  << "\nЦена: " << price << "\nПлощадь: " << area
                  << "\nЭтаж: " << floor << "\n";
    }
    void saveToFile(std::ofstream& out) const override {
        out << "3Room\n" << address << "\n" << price << "\n" << area << "\n" << floor << "\n";
    }
    void loadFromFile(std::ifstream& in) override {
        std::getline(in, address);
        in >> price >> area >> floor; in.ignore();
    }
};

//КЛАСС-КОНТЕЙНЕР 
class RealEstateAgency {
    std::vector<std::unique_ptr<Apartment>> items;
public:
    void addApartment(int rooms) {
        try {
            std::string addr; double p, a; int f;
            std::cout << "Адрес: "; std::cin.ignore();
            std::getline(std::cin, addr);
            std::cout << "Цена: ";
            if (!(std::cin >> p) || p <= 0) {
                std::cin.clear(); std::cin.ignore(32767, '\n');
                throw std::invalid_argument("Цена должна быть числом > 0");
            }
            std::cout << "Площадь: ";
            if (!(std::cin >> a) || a <= 0) {
                std::cin.clear(); std::cin.ignore(32767, '\n');
                throw std::invalid_argument("Площадь должна быть числом > 0");
            }
            std::cout << "Этаж: ";
            if (!(std::cin >> f)) {
                std::cin.clear(); std::cin.ignore(32767, '\n');
                throw std::invalid_argument("Этаж должен быть числом");
            }
            std::cin.ignore();

            if (rooms == 1) items.push_back(std::make_unique<OneRoom>(addr, p, a, f));
            else if (rooms == 2) items.push_back(std::make_unique<TwoRoom>(addr, p, a, f));
            else if (rooms == 3) items.push_back(std::make_unique<ThreeRoom>(addr, p, a, f));
            else throw std::invalid_argument("Неверное количество комнат");
            
            std::cout << "Квартира добавлена!\n";
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }

    void removeItem(int index) {
        if (items.empty()) throw std::logic_error("База пуста");
        if (index < 0 || index >= (int)items.size())
            throw std::out_of_range("Индекс " + std::to_string(index) + " вне диапазона");
        items.erase(items.begin() + index);
        std::cout << "Элемент удалён.\n";
    }

    void showAll() const {
        if (items.empty()) { std::cout << "База пуста.\n"; return; }
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << "[" << i << "] ";
            items[i]->printInfo();
        }
    }

    void showLuxury() const {
        bool found = false;
        for (const auto& it : items)
            if (it->isLuxury()) { it->printInfo(); found = true; }
        if (!found) std::cout << "Люксовых квартир (>10 млн) нет.\n";
    }

    void sortByPrice() {
        std::sort(items.begin(), items.end(),
            [](const auto& a, const auto& b) { return a->getPrice() < b->getPrice(); });
        std::cout << "Отсортировано по цене.\n";
    }
    void sortByArea() {
        std::sort(items.begin(), items.end(),
            [](const auto& a, const auto& b) { return a->getArea() < b->getArea(); });
        std::cout << "Отсортировано по площади.\n";
    }
    void sortByFloor() {
        std::sort(items.begin(), items.end(),
            [](const auto& a, const auto& b) { return a->getFloor() < b->getFloor(); });
        std::cout << "Отсортировано по этажу.\n";
    }

    void findByAddress(const std::string& addr) const {
        bool found = false;
        for (const auto& it : items)
            if (it->getAddress().find(addr) != std::string::npos) {
                it->printInfo(); found = true;
            }
        if (!found) std::cout << "Не найдено.\n";
    }
    void findByPriceRange(double minP, double maxP) const {
        bool found = false;
        for (const auto& it : items)
            if (it->getPrice() >= minP && it->getPrice() <= maxP) {
                it->printInfo(); found = true;
            }
        if (!found) std::cout << "Не найдено.\n";
    }
    void findByRooms(int rooms) const {
        bool found = false;
        for (const auto& it : items)
            if (it->getRooms() == rooms) { it->printInfo(); found = true; }
        if (!found) std::cout << "Не найдено.\n";
    }

    void saveToFile(const std::string& filename) const {
        std::ofstream out(filename);
        if (!out.is_open())
            throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
        out << items.size() << "\n";
        for (const auto& it : items) it->saveToFile(out);
        if (!out) throw std::runtime_error("Ошибка записи в файл");
        std::cout << "Сохранено в " << filename << "\n";
    }

    void loadFromFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in.is_open())
            throw std::runtime_error("Не удалось открыть файл: " + filename);
        size_t n; in >> n; in.ignore();
        items.clear();
        for (size_t i = 0; i < n; ++i) {
            std::string type;
            std::getline(in, type);
            std::unique_ptr<Apartment> item;
            if (type == "1Room") item = std::make_unique<OneRoom>();
            else if (type == "2Room") item = std::make_unique<TwoRoom>();
            else if (type == "3Room") item = std::make_unique<ThreeRoom>();
            else throw std::runtime_error("Некорректный формат файла");
            item->loadFromFile(in);
            items.push_back(std::move(item));
        }
        std::cout << "Загружено " << items.size() << " записей.\n";
    }
};

//ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
int readInt(const std::string& prompt) {
    while (true) {
        try {
            std::cout << prompt;
            int v;
            if (!(std::cin >> v)) {
                std::cin.clear(); std::cin.ignore(32767, '\n');
                throw std::invalid_argument("Введено не число");
            }
            std::cin.ignore();
            return v;
        } catch (const std::invalid_argument& e) {
            std::cerr << "Ошибка: " << e.what() << ". Повторите.\n";
        }
    }
}

//ГЛАВНОЕ МЕНЮ 
int main() {
    RealEstateAgency agency;
    const std::string file = "apartments.txt";
    int choice = 0;

    while (true) {
        std::cout << "\n===== АГЕНТСТВО НЕДВИЖИМОСТИ =====\n"
                  << "1. Добавить 1-комн.\n2. Добавить 2-комн.\n3. Добавить 3-комн.\n"
                  << "4. Показать всё\n5. Показать люкс (>10 млн)\n"
                  << "6. Удалить по индексу\n"
                  << "7. Сортировать по цене\n8. Сортировать по площади\n9. Сортировать по этажу\n"
                  << "10. Поиск по адресу\n11. Поиск по цене (диапазон)\n12. Поиск по комнатам\n"
                  << "13. Сохранить в файл\n14. Загрузить из файла\n0. Выход\n"
                  << "Выбор: ";

        if (!(std::cin >> choice)) {
            std::cin.clear(); std::cin.ignore(32767, '\n');
            std::cerr << "Ошибка: введено не число.\n";
            continue;
        }
        std::cin.ignore();

        try {
            switch (choice) {
                case 1: agency.addApartment(1); break;
                case 2: agency.addApartment(2); break;
                case 3: agency.addApartment(3); break;
                case 4: agency.showAll(); break;
                case 5: agency.showLuxury(); break;
                case 6: {
                    int idx = readInt("Индекс для удаления: ");
                    agency.removeItem(idx);
                    break;
                }
                case 7: agency.sortByPrice(); break;
                case 8: agency.sortByArea(); break;
                case 9: agency.sortByFloor(); break;
                case 10: {
                    std::string t; std::cout << "Адрес (часть): "; std::getline(std::cin, t);
                    agency.findByAddress(t); break;
                }
                case 11: {
                    double a, b;
                    std::cout << "Мин. цена: "; std::cin >> a;
                    std::cout << "Макс. цена: "; std::cin >> b;
                    std::cin.ignore();
                    agency.findByPriceRange(a, b); break;
                }
                case 12: {
                    int r = readInt("Количество комнат (1-3): ");
                    agency.findByRooms(r); break;
                }
                case 13: agency.saveToFile(file); break;
                case 14: agency.loadFromFile(file); break;
                case 0: std::cout << "Выход.\n"; return 0;
                default: std::cout << "Неверный пункт.\n";
            }
        } catch (const std::out_of_range& e) {
            std::cerr << "Ошибка диапазона: " << e.what() << "\n";
        } catch (const std::invalid_argument& e) {
            std::cerr << "Неверный аргумент: " << e.what() << "\n";
        } catch (const std::logic_error& e) {
            std::cerr << "Логическая ошибка: " << e.what() << "\n";
        } catch (const std::runtime_error& e) {
            std::cerr << "Ошибка выполнения: " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }
}
```
# Вывод

# Контрольные вопросы

### 1. Что такое сериализация? Для чего она нужна?
**Сериализация** — это процесс преобразования структуры данных или состояния объекта в формат, пригодный для хранения или передачи. 
**Нужна для:** сохранения объектов на диск (в файл или базу данных), передачи данных по сети, межпроцессного взаимодействия и кэширования. Обратный процесс называется десериализацией.

### 2. Какие способы сериализации в C++ вы знаете?
*   **Текстовые форматы:** JSON, XML, YAML, CSV, а также стандартные потоки ввода-вывода.
*   **Бинарные форматы:** Protocol Buffers, FlatBuffers, MessagePack, Boost.Serialization, Cereal, а также прямая запись сырой памяти (raw binary).

### 3. В чём преимущества и недостатки текстовой сериализации?
*   **Преимущества:** Человекочитаемость (легко отлаживать и редактировать вручную), кроссплатформенность, независимость от архитектуры.
*   **Недостатки:** Большой размер данных, низкая скорость чтения/записи, необходимость парсинга и обработки кодировок.

### 4. В чём преимущества и недостатки бинарной сериализации?
*   **Преимущества:** Компактный размер, очень высокая скорость обработки, точное сохранение типов данных.
*   **Недостатки:** Нечитаема для человека, сложность отладки, зависимость от порядка байт (endianness) и выравнивания структур (если не используется специальный формат вроде Protobuf).

### 5. Что такое исключение? Для чего нужен механизм исключений?
**Исключение** — это событие, нарушающее нормальный ход выполнения программы (ошибка или нестандартная ситуация). 
**Механизм нужен для:** отделения логики обработки ошибок от основной бизнес-логики, предотвращения тихих сбоев и удобной передачи информации об ошибке вверх по стеку вызовов без необходимости проверять коды возврата на каждом шаге.

### 6. Какие конструкции используются для работы с исключениями?
*   **throw:** генерирует (выбрасывает) объект исключения и передаёт управление ближайшему обработчику.
*   **try:** обозначает блок кода, внутри которого могут произойти исключения.
*   **catch:** обозначает блок кода, который перехватывает и обрабатывает исключение определённого типа, выброшенное в блоке try.

### 7. В чём разница между catch (const std::exception& e) и catch (...)?
*   **catch (const std::exception& e):** перехватывает все стандартные исключения C++ (и пользовательские, наследующиеся от него) по константной ссылке, позволяя прочитать сообщение об ошибке без копирования объекта.
*   **catch (...):** это «catch-all» блок. Он перехватывает абсолютно любое исключение, включая нестандартные (например, целые числа или указатели). Обычно ставится в самом конце как страховка.

### 8. Какие стандартные классы исключений вы знаете?
Базовый класс — **std::exception**. От него наследуются:
*   **Логические ошибки:** invalid_argument, out_of_range, domain_error.
*   **Ошибки времени выполнения:** runtime_error, overflow_error, underflow_error.
*   **Специфичные:** bad_alloc (ошибка памяти), bad_cast (ошибка приведения типов), bad_typeid, ios_base::failure (ошибки потоков).

### 9. Как создать собственный класс исключения?
Необходимо создать класс, публично наследующийся от std::exception или std::runtime_error. В нём нужно переопределить виртуальный метод what(), чтобы он возвращал строку с описанием ошибки, и добавить конструкторы для передачи пользовательских данных об ошибке.

### 10. Почему деструкторы не должны выбрасывать исключения?
Если деструктор выбросит исключение в момент, когда другое исключение уже обрабатывается (идёт раскрутка стека), стандарт C++ предписывает немедленно вызвать std::terminate(), что приведёт к аварийному завершению программы. Это также нарушает гарантии безопасного освобождения ресурсов.

### 11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?
У объекта потока (например, cin) можно вызвать метод установки маски исключений, указав биты ошибок (например, сбой формата или аппаратная ошибка). После этого при некорректном вводе поток автоматически выбросит стандартное исключение для потоков, которое можно перехватить в блоке try-catch.

### 12. Как обрабатывать ошибки при работе с файлами с помощью исключений?
Аналогично вводу: у файлового потока (ifstream/ofstream) настраивается маска исключений. При неудачном открытии файла или ошибке чтения поток сам выбросит исключение. Альтернативный способ — вручную проверять состояние потока после операций и генерировать исключение через throw, если обнаружена ошибка.

### 13. Что такое RAII? Как он связан с исключениями?
**RAII (Resource Acquisition Is Initialization)** — идиома, при которой выделение ресурса происходит при создании объекта, а освобождение — при его уничтожении (в деструкторе).
**Связь:** RAII обеспечивает безопасность при работе с исключениями. Если происходит ошибка и стек начинает раскручиваться, локальные объекты автоматически уничтожаются, и их деструкторы гарантированно освобождают ресурсы, предотвращая утечки.

### 14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?
По умолчанию оператор new выбрасывает исключение std::bad_alloc при нехватке памяти, которое нужно перехватывать в блоке catch. Альтернативный подход — использовать версию new без выбрасывания исключений (nothrow), которая при ошибке просто вернёт нулевой указатель, позволяя обработать ошибку стандартной проверкой на ноль.

### 15. В каких ситуациях в вашем проекте используются исключения?
*(Обобщённый ответ для типового проекта)*
Исключения используются для обработки действительно нештатных ситуаций, которые нельзя или нецелесообразно обрабатывать локально: 
*   Ошибки ввода-вывода (не удалось открыть файл, разорвано сетевое соединение).
*   Некорректные данные от пользователя или внешних API.
*   Нарушение бизнес-инвариантов (попытка разделить на ноль, обращение к несуществующему элементу).
*   Нехватка системных ресурсов.