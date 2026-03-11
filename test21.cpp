#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Интерфейс наблюдателя
class Customer
{
public:
    virtual ~Customer() {}
    virtual void update(const string& discountMessage) = 0;
    virtual string getName() const = 0;
};

// Базовый класс для всех клиентов
class RegularCustomer : public Customer
{
private:
    string name;

public:
    RegularCustomer(const string& n) : name(n) {}

    string getName() const override
    {
        return name;
    }

    void update(const string& discountMessage) override
    {
        cout << "Regular customer " << name << " received: " << discountMessage << endl;
    }
};

// Дополнительный тип клиента для примера
class VipCustomer : public Customer
{
private:
    string name;
    int bonusPoints;

public:
    VipCustomer(const string& n, int points = 100) : name(n), bonusPoints(points) {}

    string getName() const override
    {
        return name + " (VIP)";
    }

    void update(const string& discountMessage) override
    {
        cout << "VIP customer " << name << " with " << bonusPoints
            << " bonus points received: " << discountMessage << endl;
    }
};

// Наблюдаемый объект (Магазин)
class Store
{
private:
    vector<Customer*> customers;
    string currentDiscount;

public:
    void subscribe(Customer* cust)
    {
        customers.push_back(cust);
        cout << "Customer " << cust->getName() << " subscribed" << endl;
    }

    void unsubscribe(Customer* cust)
    {
        auto iterator = find(customers.begin(), customers.end(), cust);
        if (iterator != customers.end())
        {
            customers.erase(iterator);
            cout << "Customer " << cust->getName() << " unsubscribed" << endl;
        }
    }

    void notify()
    {
        // Запуск уведомлений 1
        cout << "\n=== Notifying customers about discount ===\n";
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

int main()
{
    setlocale(LC_ALL, "RUS");

    Store store;

    RegularCustomer bob("Bob");
    RegularCustomer alice("Alice");
    VipCustomer charlie("Charlie", 500);
    VipCustomer diana("Diana", 1000);

    store.subscribe(&bob);
    store.subscribe(&alice);
    store.subscribe(&charlie);
    store.subscribe(&diana);

    store.setDiscount("Скидка 20% на всё!");

    store.unsubscribe(&alice);

    store.setDiscount("Скидка 30% на электронику!");

    return 0;
}