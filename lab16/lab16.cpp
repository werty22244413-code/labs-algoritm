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

    // Клонирование через виртуальный метод (через сериализацию/фабрику)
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