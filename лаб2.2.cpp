#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Контейнеризируемый класс - Взлетная полоса
class VzletnayaPolosa {
private:
    int nomer;
    bool zanyata;

public:
    VzletnayaPolosa(int num) : nomer(num), zanyata(false) {}

    // Получить номер полосы
    int getNomer() const { return nomer; }

    // Проверить занятость
    bool getZanyata() const { return zanyata; }

    // Занять полосу
    void zanyat() { zanyata = true; }

    // Освободить полосу
    void osvobodit() { zanyata = false; }

    // Информация о полосе
    string getInfo() const {
        return "Взлетная полоса " + to_string(nomer) +
            " Статус: " + (zanyata ? "ЗАНЯТА" : "СВОБОДНА");
    }
};

// Контейнерный класс - Аэропорт (Singleton)
class Aeroport {
private:
    static Aeroport* instance;
    vector<VzletnayaPolosa*> polosi;

    // Приватные конструкторы
    Aeroport() = default;
    Aeroport(const Aeroport&) = delete;
    Aeroport& operator=(const Aeroport&) = delete;

public:
    // Получение экземпляра Singleton
    static Aeroport* getInstance() {
        if (!instance) {
            instance = new Aeroport();
        }
        return instance;
    }

    // Добавление взлетной полосы с проверками
    void dobavitPolosu(int nomer) {
        // Проверка корректности номера полосы
        if (nomer <= 0) {
            cout << "Ошибка: номер полосы должен быть положительным числом!" << endl;
            return;
        }

        // Проверка на дублирование номеров
        for (VzletnayaPolosa* polosa : polosi) {
            if (polosa->getNomer() == nomer) {
                cout << "Ошибка: полоса с номером " << nomer << " уже существует!" << endl;
                return;
            }
        }

        polosi.push_back(new VzletnayaPolosa(nomer));
        cout << "Добавлена взлетная полоса №" << nomer << endl;
    }

    // Поиск свободной полосы
    VzletnayaPolosa* naytiSvobodnuyuPolosu() {
        auto it = find_if(polosi.begin(), polosi.end(),
            [](VzletnayaPolosa* polosa) { return !polosa->getZanyata(); });

        if (it != polosi.end()) {
            cout << "Найдена свободная полоса №" << (*it)->getNomer() << endl;
            return *it;
        }
        else {
            cout << "Свободных полос нет!" << endl;
            return nullptr;
        }
    }

    // Занять полосу по номеру
    bool zanyatPolosu(int nomer) {
        for (VzletnayaPolosa* polosa : polosi) {
            if (polosa->getNomer() == nomer && !polosa->getZanyata()) {
                polosa->zanyat();
                cout << "Полоса №" << nomer << " занята" << endl;
                return true;
            }
        }
        cout << "Не удалось занять полосу №" << nomer << " (не найдена или уже занята)" << endl;
        return false;
    }

    // Освободить полосу по номеру
    bool osvoboditPolosu(int nomer) {
        for (VzletnayaPolosa* polosa : polosi) {
            if (polosa->getNomer() == nomer) {
                polosa->osvobodit();
                cout << "Полоса №" << nomer << " освобождена" << endl;
                return true;
            }
        }
        cout << "Полоса №" << nomer << " не найдена" << endl;
        return false;
    }

    // Получить информацию о всех полосах
    void pokazatVsePolosi() const {
        cout << "=== Статус взлетных полос аэропорта ===" << endl;
        if (polosi.empty()) {
            cout << "Взлетные полосы отсутствуют" << endl;
        }
        else {
            for (const VzletnayaPolosa* polosa : polosi) {
                cout << polosa->getInfo() << endl;
            }
        }
        cout << "========================================" << endl;
    }

    // Деструктор
    ~Aeroport() {
        for (VzletnayaPolosa* polosa : polosi) {
            delete polosa;
        }
    }
};

// Инициализация статического члена
Aeroport* Aeroport::instance = nullptr;

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== АЭРОПОРТ ===" << endl;

    // Получаем экземпляр аэропорта (Singleton)
    Aeroport* aeroport = Aeroport::getInstance();

    // Добавляем взлетные полосы (включая проверки)
    cout << "\nДобавляем взлетные полосы:" << endl;
    aeroport->dobavitPolosu(1);
    aeroport->dobavitPolosu(2);
    aeroport->dobavitPolosu(3);

    // Пытаемся добавить полосу с некорректным номером
    cout << "\nПопытка добавить полосу с некорректным номером:" << endl;
    aeroport->dobavitPolosu(1);

    // Пытаемся добавить полосу с существующим номером
    cout << "\nПопытка добавить полосу с существующим номером:" << endl;
    aeroport->dobavitPolosu(2);

    // Демонстрация работы
    cout << "\nНачальное состояние:" << endl;
    aeroport->pokazatVsePolosi();

    // Занимаем полосы
    cout << "Занимаем полосы:" << endl;
    aeroport->zanyatPolosu(2);
    aeroport->zanyatPolosu(1);

    cout << "\nТекущее состояние:" << endl;
    aeroport->pokazatVsePolosi();

    // Поиск свободной полосы
    cout << "Поиск свободной полосы:" << endl;
    VzletnayaPolosa* svobodnayaPolosa = aeroport->naytiSvobodnuyuPolosu();

    // Освобождаем полосу
    cout << "\nОсвобождаем полосу:" << endl;
    aeroport->osvoboditPolosu(2);

    cout << "\nФинальное состояние:" << endl;
    aeroport->pokazatVsePolosi();

    return 0;
}