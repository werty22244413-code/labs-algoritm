# Лабораторная работа №16

**Студент:** Черников Роман Сергеевич  
**Группа:** ПИЖ-6-о-25-1  
**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 14  
**Уровень:** Продвинутый

---

## Цель работы

1. Освоить принципы объектно-ориентированного проектирования
иерархий классов
2. Научиться использовать наследование для создания родственных
типов
3. Освоить виртуальные методы и позднее связывание
(полиморфизм)
4. Изучить абстрактные классы и чисто виртуальные методы
5. Освоить построение диаграмм классов UML для визуализации
архитектуры
6. Разработать проектное решение для выбранной предметной
области

## Код программы

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
using namespace std;

// Паттерн Стратегия: расчёт стоимости приёма 
class PricingStrategy {
public:
    virtual double price(double base) const = 0;
    virtual string name() const = 0;
    virtual ~PricingStrategy() {}
};
class StandardPricing : public PricingStrategy {
public:
    double price(double b) const override { return b; }
    string name() const override { return "Стандарт"; }
};
class DiscountPricing : public PricingStrategy { // льготники -20%
public:
    double price(double b) const override { return b * 0.8; }
    string name() const override { return "Льгота(-20%)"; }
};
class VIPPricing : public PricingStrategy { // VIP +50%
public:
    double price(double b) const override { return b * 1.5; }
    string name() const override { return "VIP(+50%)"; }
};

// Базовый абстрактный класс 
class Person {
protected:
    string name;
    int age;
    static int count;           // статический счётчик объектов
public:
    Person(const string& n, int a) : name(n), age(a) { ++count; }
    virtual ~Person() { --count; }
    static int getCount() { return count; }

    virtual string getRole() const = 0;                 // чисто виртуальный
    virtual double basePrice() const = 0;               // чисто виртуальный
    virtual string info() const {
        return getRole() + ": " + name + ", " + to_string(age) + " лет";
    }
    virtual string serialize() const {                  // для сохранения в файл
        return getRole() + ";" + name + ";" + to_string(age);
    }
    string getName() const { return name; }
};
int Person::count = 0;

//Производные классы 
class Patient : public Person {
    string diagnosis;
public:
    Patient(const string& n, int a, const string& d) : Person(n, a), diagnosis(d) {}
    string getRole() const override { return "Пациент"; }
    double basePrice() const override { return 1500; }
    string info() const override { return Person::info() + ", диагноз: " + diagnosis; }
    string serialize() const override {
        return Person::serialize() + ";" + diagnosis;
    }
    string getDiagnosis() const { return diagnosis; }
};

class Doctor : public Person {
    string specialty;
public:
    Doctor(const string& n, int a, const string& s) : Person(n, a), specialty(s) {}
    string getRole() const override { return "Врач"; }
    double basePrice() const override { return 3000; }
    string info() const override { return Person::info() + ", специальность: " + specialty; }
    string serialize() const override {
        return Person::serialize() + ";" + specialty;
    }
};

class Nurse : public Person {
    int shiftHours;
public:
    Nurse(const string& n, int a, int h) : Person(n, a), shiftHours(h) {}
    string getRole() const override { return "Медсестра"; }
    double basePrice() const override { return 1200; }
    string info() const override { return Person::info() + ", смена: " + to_string(shiftHours) + " ч"; }
    string serialize() const override {
        return Person::serialize() + ";" + to_string(shiftHours);
    }
};

//Система управления поликлиникой 
class Clinic {
    vector<unique_ptr<Person>> people;
    unique_ptr<PricingStrategy> pricing;
public:
    Clinic() : pricing(new StandardPricing()) {}

    void setPricing(unique_ptr<PricingStrategy> p) { pricing = move(p); }
    string pricingName() const { return pricing->name(); }

    void add(unique_ptr<Person> p) { people.push_back(move(p)); }

    void list() const {
        cout << "\n--- Список (" << people.size() << " чел., всего живых объектов: "
             << Person::getCount() << ") ---\n";
        for (size_t i = 0; i < people.size(); ++i)
            cout << i + 1 << ". " << people[i]->info()
                 << " | приём: " << pricing->price(people[i]->basePrice()) << " руб.\n";
    }

    // Полиморфный расчёт: стоимость приёма через стратегию
    double totalCost() const {
        double s = 0;
        for (auto& p : people) s += pricing->price(p->basePrice());
        return s;
    }

    // Клонирование через виртуальный метод 
    void cloneAll(Clinic& dst) const {
        for (auto& p : people) dst.add(fromSerialized(p->serialize()));
    }

    // Фабрика объектов по строке сериализации
    static unique_ptr<Person> fromSerialized(const string& line) {
        stringstream ss(line);
        string role, name, extra;
        getline(ss, role, ';'); getline(ss, name, ';'); getline(ss, extra, ';');
        // extra содержит age;field
        size_t pos = extra.find(';');
        int age = stoi(extra.substr(0, pos));
        string field = extra.substr(pos + 1);
        if (role == "Пациент") return make_unique<Patient>(name, age, field);
        if (role == "Врач")    return make_unique<Doctor>(name, age, field);
        if (role == "Медсестра") return make_unique<Nurse>(name, age, stoi(field));
        return nullptr;
    }

    void save(const string& fn) const {
        ofstream f(fn);
        if (!f) { cout << "Ошибка сохранения!\n"; return; }
        for (auto& p : people) f << p->serialize() << "\n";
        cout << "Сохранено в " << fn << "\n";
    }

    void load(const string& fn) {
        ifstream f(fn);
        if (!f) { cout << "Файл не найден!\n"; return; }
        people.clear();
        string line;
        while (getline(f, line)) if (!line.empty()) add(fromSerialized(line));
        cout << "Загружено " << people.size() << " записей.\n";
    }
};

// Меню 
int main() {
    Clinic clinic;
    int choice;
    do {
        cout << "\n===== ПОЛИКЛИНИКА =====\n"
             << "1. Добавить пациента\n"
             << "2. Добавить врача\n"
             << "3. Добавить медсестру\n"
             << "4. Показать всех\n"
             << "5. Сменить тариф (" << clinic.pricingName() << ")\n"
             << "6. Итоговая стоимость приёмов\n"
             << "7. Сохранить в файл\n"
             << "8. Загрузить из файла\n"
             << "0. Выход\n> ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string n, d; int a;
            cout << "Имя: "; getline(cin, n);
            cout << "Возраст: "; cin >> a; cin.ignore();
            cout << "Диагноз: "; getline(cin, d);
            clinic.add(make_unique<Patient>(n, a, d));
        } else if (choice == 2) {
            string n, s; int a;
            cout << "Имя: "; getline(cin, n);
            cout << "Возраст: "; cin >> a; cin.ignore();
            cout << "Специальность: "; getline(cin, s);
            clinic.add(make_unique<Doctor>(n, a, s));
        } else if (choice == 3) {
            string n; int a, h;
            cout << "Имя: "; getline(cin, n);
            cout << "Возраст: "; cin >> a;
            cout << "Часы смены: "; cin >> h; cin.ignore();
            clinic.add(make_unique<Nurse>(n, a, h));
        } else if (choice == 4) {
            clinic.list();
        } else if (choice == 5) {
            cout << "1-Стандарт 2-Льгота 3-VIP: ";
            int t; cin >> t; cin.ignore();
            if (t == 1) clinic.setPricing(make_unique<StandardPricing>());
            else if (t == 2) clinic.setPricing(make_unique<DiscountPricing>());
            else if (t == 3) clinic.setPricing(make_unique<VIPPricing>());
        } else if (choice == 6) {
            cout << "Итого (" << clinic.pricingName() << "): "
                 << clinic.totalCost() << " руб.\n";
        } else if (choice == 7) {
            clinic.save("clinic.txt");
        } else if (choice == 8) {
            clinic.load("clinic.txt");
        }
    } while (choice != 0);

    cout << "Выход. Объектов осталось: " << Person::getCount() << "\n";
    return 0;
}
```
# Вывод
![alt text](image.png)

# Контрольные вопросы

### 1. Что такое наследование? Какие виды наследования есть в C++?
**Наследование** — механизм ООП, позволяющий одному классу (производному) заимствовать свойства и методы другого класса (базового), расширяя или переопределяя их.
**Виды наследования в C++:**
*   **По количеству базовых классов:** одиночное (один предок) и множественное (несколько предков).
*   **По спецификатору доступа:** `public`, `protected`, `private` наследование.
*   **По структуре:** линейное, иерархическое, ромбовидное (виртуальное наследование для решения проблемы «ромба»).

### 2. Что такое открытое (public) наследование? Какое отношение оно реализует?
При `public` наследовании `public`-члены базового класса остаются `public` в производном, а `protected` остаются `protected`. `private`-члены наследуются, но недоступны напрямую.
**Отношение:** Реализует отношение **«IS-A» (является)**. Производный класс *является* разновидностью базового (например, `Dog` IS-A `Animal`). Это основа полиморфизма.

### 3. Что такое виртуальный метод? Для чего он нужен?
**Виртуальный метод** — метод базового класса, объявленный с ключевым словом `virtual`. Он может быть переопределён в производных классах.
**Нужен для:** реализации **динамического полиморфизма**. При вызове метода через указатель или ссылку на базовый класс программа в рантайме определяет реальный тип объекта и вызывает правильную (переопределённую) версию метода.

### 4. Что такое чисто виртуальный метод и абстрактный класс?
*   **Чисто виртуальный метод** — виртуальный метод без реализации, объявленный как `virtual void func() = 0;`.
*   **Абстрактный класс** — класс, содержащий хотя бы один чисто виртуальный метод. **Невозможно создать объект** абстрактного класса. Он служит только как интерфейс/контракт для наследников.

### 5. Почему деструктор базового класса должен быть виртуальным?
Если удалять объект производного класса через указатель на базовый (`delete base_ptr`), а деструктор базового класса **не виртуальный**, вызовется только деструктор базового класса. Деструктор производного класса **не вызовется**, что приведёт к **утечке ресурсов** (неосвобождённая память, незакрытые файлы и т.д.).

### 6. Что такое позднее связывание (динамический полиморфизм)?
**Позднее (динамическое) связывание** — механизм, при котором конкретная версия метода выбирается **во время выполнения программы** (в рантайме), а не на этапе компиляции. В C++ реализуется через виртуальные методы и таблицу виртуальных функций (**vtable**). Каждый объект с виртуальными методами содержит скрытый указатель **vptr** на vtable своего класса.

### 7. Как переопределить метод в производном классе? Что такое override?
Чтобы переопределить метод, нужно объявить в производном классе метод с **точно такой же сигнатурой** (имя, параметры, const-квалификатор), как в базовом, и пометить его `virtual` (или не помечать — виртуальность наследуется).
**`override`** — спецификатор (появился в C++11), который явно указывает компилятору, что метод переопределяет виртуальный метод базового класса. Если сигнатуры не совпадают, компилятор выдаст **ошибку**, что защищает от опечаток.

### 8. Что такое RTTI? Как работает dynamic_cast?
**RTTI (Run-Time Type Information)** — механизм, позволяющий получать информацию о типе объекта во время выполнения.
**`dynamic_cast`** — оператор безопасного приведения типов вниз по иерархии наследования.
*   Для **указателей:** если приведение невозможно (объект не является нужным типом), возвращает `nullptr`.
*   Для **ссылок:** при неудаче бросает исключение `std::bad_cast`.
Требует наличия хотя бы одного виртуального метода в классе (иначе RTTI не работает).


