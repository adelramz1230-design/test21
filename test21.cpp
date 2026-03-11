#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // для std::find
using namespace std;

//Интерфейс наблюдателя
class Customer
{
public:
    virtual ~Customer() {}
    virtual void update(const string& discountMessage) = 0;
};

class Store
{
private:
    vector< Customer*> customers; //Список подписчиков на сигнал
    string currentDiscount = "";
public:
    void subscribe(Customer* cust)
    {
        customers.push_back(cust);
    }
    void unsubscribe(Customer* cust)
    {
        auto iterator = find(customers.begin(), customers.end(), cust);
        if (iterator != customers.end())
        {
            customers.erase(iterator);
        }
    }
    void notify()
    { //Запуск уведомлений
        for (auto cust : customers)
        {
            cust->update(currentDiscount);
        }
    }
    void setDiscount(const string& disc)
    {
        currentDiscount = disc;
        notify();
    }

};

class RegularCustomer : public Customer
{
private:
    string name = "";
public:
    RegularCustomer(const string& n) :name(n) {}
    void update(const string& message) override
    {
        cout << "Покупатель " << name << " получил уведомление: " << message << endl;
    }
};

class VIPCustomer : public Customer
{
private:
    string name = "";
public:
    VIPCustomer(const string& n) :name(n) {}
    void update(const string& message) override
    {
        cout
            << "VIP Покупатель "
            << name
            << " получил ЭКСКЛЮЗИВНОЕ уведомление: "
            << message
            << " + БОНУС!"
            << endl;
    }
};

// Новый класс наблюдателя - EmailCustomer
class EmailCustomer : public Customer
{
private:
    string name = "";
public:
    EmailCustomer(const string& n) : name(n) {}

    void update(const string& message) override
    {
        cout << "Email to " << name << ": " << message << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "RUS");
    Store store;
    RegularCustomer yamilya("Ямиля");
    RegularCustomer vika("Вика");
    VIPCustomer  leyla("Лейла");

    store.subscribe(&yamilya);
    store.subscribe(&vika);
    store.subscribe(&leyla);

    store.setDiscount("Скидка 20% на все товары!");
    cout << endl;

    // Отписываем Вику
    store.unsubscribe(&vika);

    // Создаем и подписываем нового наблюдателя EmailCustomer
    EmailCustomer david("Дэвид");
    store.subscribe(&david);

    // Тестируем с новой скидкой после отписки Боба (в нашем случае Вики)
    store.setDiscount("Скидка 90% на все товары!");

    return 0;
}