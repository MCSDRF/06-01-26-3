#include <iostream>
#include <string>

using namespace std;

// ==================== БАЗОВЫЙ КЛАСС "ДОМАШНЕЕ ЖИВОТНОЕ" ====================
// Этот класс является абстрактным, так как содержит чистые виртуальные функции
class Pet {
protected:
    string name;      // Имя животного (например "Бобик", "Мурка")
    int age;          // Возраст животного в годах
    string color;     // Цвет животного (например "белый", "рыжий")

public:
    // Конструктор - вызывается при создании любого животного
    // Использует список инициализации для заполнения полей
    Pet(string n, int a, string c) : name(n), age(a), color(c) {}

    // Виртуальный деструктор - необходим для правильного удаления объектов-наследников
    // Без него возможна утечка памяти при полиморфизме
    virtual ~Pet() {}

    // ЧИСТО ВИРТУАЛЬНЫЕ ФУНКЦИИ (= 0)
    // Каждый класс-наследник ОБЯЗАН переопределить эти функции
    virtual void Sound() = 0;      // Издает звук животного (вывод в консоль)
    virtual void Type() = 0;       // Отображает название подвида

    // ОБЫЧНАЯ ВИРТУАЛЬНАЯ ФУНКЦИЯ
    // Ее можно переопределить, но не обязательно
    // Показывает имя животного
    virtual void Show() {
        cout << "Imya: " << name << endl;
    }

    // Дополнительный метод - показывает ВСЕ характеристики животного
    // Этот метод НЕ виртуальный - он вызывает виртуальные методы
    // Это пример паттерна "Шаблонный метод" (Template Method)
    void ShowCharacteristics() {
        Show();                      // Показываем имя (виртуальный вызов)
        cout << "Vozrast: " << age << " let" << endl;   // Возраст
        cout << "Tsvet: " << color << endl;              // Цвет
        Type();                      // Показываем вид (виртуальный вызов)
        cout << "Zvuk: ";
        Sound();                     // Показываем звук (виртуальный вызов)
        cout << endl;
    }
};

// ==================== КЛАСС "СОБАКА" ====================
// Наследуется от Pet, переопределяет все чисто виртуальные функции
class Dog : public Pet {
private:
    string breed;     // Порода собаки (например "немецкая овчарка", "такса")

public:
    // Конструктор: вызывает конструктор Pet, затем инициализирует breed
    Dog(string n, int a, string c, string b)
        : Pet(n, a, c), breed(b) {
    }

    // Переопределяем метод Sound - собака лает
    void Sound() override {
        cout << "Gav-gav! Woof-woof!";
    }

    // Переопределяем метод Show - добавляем слово "Собака"
    void Show() override {
        cout << "Sobaka po imeni: " << name << endl;
    }

    // Переопределяем метод Type - показываем породу
    void Type() override {
        cout << "Vid: Sobaka (poroda: " << breed << ")" << endl;
    }
};

// ==================== КЛАСС "КОШКА" ====================
class Cat : public Pet {
private:
    bool isIndoor;    // true - домашняя (живет в квартире), false - уличная (гуляет сама по себе)

public:
    // Конструктор: вызывает Pet, инициализирует isIndoor
    Cat(string n, int a, string c, bool indoor)
        : Pet(n, a, c), isIndoor(indoor) {
    }

    // Переопределяем Sound - кошка мяукает
    void Sound() override {
        cout << "Myau-myau! Meow-meow!";
    }

    // Переопределяем Show - добавляем слово "Кошка"
    void Show() override {
        cout << "Koshka po imeni: " << name << endl;
    }

    // Переопределяем Type - показываем: домашняя или уличная
    void Type() override {
        cout << "Vid: Koshka (" << (isIndoor ? "domashnyaya" : "ulichnaya") << ")" << endl;
    }
};

// ==================== КЛАСС "ПОПУГАЙ" ====================
class Parrot : public Pet {
private:
    bool canTalk;     // true - умеет говорить слова, false - только чирикает

public:
    // Конструктор
    Parrot(string n, int a, string c, bool talk)
        : Pet(n, a, c), canTalk(talk) {
    }

    // Переопределяем Sound - если говорящий, то говорит, если нет - чирикает
    void Sound() override {
        if (canTalk) {
            cout << "Privet! Kak dela? Chirik-chirik!";
        }
        else {
            cout << "Chirik-chirik!";
        }
    }

    // Переопределяем Show - добавляем слово "Попугай"
    void Show() override {
        cout << "Popugay po imeni: " << name << endl;
    }

    // Переопределяем Type - показываем: говорящий или обычный
    void Type() override {
        cout << "Vid: Popugay (" << (canTalk ? "govoryashchiy" : "obychnyy") << ")" << endl;
    }
};

// ==================== КЛАСС "ХОМЯК" ====================
class Hamster : public Pet {
private:
    bool isActive;    // true - активный (бегает, играет), false - спокойный (больше спит)

public:
    // Конструктор
    Hamster(string n, int a, string c, bool active)
        : Pet(n, a, c), isActive(active) {
    }

    // Переопределяем Sound - звук зависит от активности
    void Sound() override {
        if (isActive) {
            cout << "Pi-pi-pi! (begaet po kletke)";
        }
        else {
            cout << "Pi... (tiho spit)";
        }
    }

    // Переопределяем Show - добавляем слово "Хомяк"
    void Show() override {
        cout << "Homyak po imeni: " << name << endl;
    }

    // Переопределяем Type - показываем: активный или спокойный
    void Type() override {
        cout << "Vid: Homyak (" << (isActive ? "aktivnyy" : "spokoynyy") << ")" << endl;
    }
};

// ==================== ФУНКЦИЯ ДЛЯ ДЕМОНСТРАЦИИ ПОЛИМОРФИЗМА ====================
// Принимает УКАЗАТЕЛЬ на базовый класс Pet
// Благодаря полиморфизму может работать с ЛЮБЫМ животным (Dog, Cat, Parrot, Hamster)
void demonstratePet(Pet* pet) {
    cout << "\n--- Informatsiya o zhivotnom ---" << endl;
    pet->ShowCharacteristics();  // Вызываем метод - он сам вызовет нужные Sound, Show, Type
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    cout << "========== ZADANIE 3: Domashnie zhivotnye ==========" << endl;

    // СОЗДАНИЕ ОБЪЕКТОВ ВСЕХ ЖИВОТНЫХ
    // Собака: имя, возраст, цвет, порода
    Dog dog("Rex", 3, "korichnevyy", "nemetskaya ovcharka");

    // Кошка: имя, возраст, цвет, домашняя? (true - да)
    Cat cat("Murka", 2, "belaya", true);

    // Попугай: имя, возраст, цвет, говорящий? (true - да)
    Parrot parrot("Kesha", 1, "zelenyy", true);

    // Хомяк: имя, возраст, цвет, активный? (false - спокойный)
    Hamster hamster("Homa", 1, "seryy", false);

    // ДЕМОНСТРАЦИЯ ЧЕРЕЗ УКАЗАТЕЛЬ НА БАЗОВЫЙ КЛАСС (ПОЛИМОРФИЗМ)
    // Передаем адреса объектов в функцию
    demonstratePet(&dog);
    demonstratePet(&cat);
    demonstratePet(&parrot);
    demonstratePet(&hamster);

    // АЛЬТЕРНАТИВНЫЙ СПОСОБ - ПРЯМОЙ ВЫЗОВ МЕТОДОВ
    cout << "\n\n=== Pryamoy vyzov metodov ===" << endl;
    cout << "Sobaka: ";
    dog.Sound();           // Вызываем напрямую
    cout << " Ee imya - ";
    dog.Show();
    cout << " ";
    dog.Type();

    cout << "\n\n=== Sozdaem eshche odnu koshku - ulichnuyu ===" << endl;
    Cat streetCat("Barsik", 4, "ryzhiy", false);  // false - уличная кошка
    demonstratePet(&streetCat);

    cout << "\n\n=== Sozdaem aktivnogo homyaka ===" << endl;
    Hamster activeHamster("Shustrik", 2, "belyy", true);  // true - активный
    demonstratePet(&activeHamster);

    return 0;  // Успешное завершение программы
}