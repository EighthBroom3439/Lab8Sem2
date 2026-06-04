#include <iomanip>
#include <iostream>
#include <set>
#include <unordered_set>
#include <fstream>
class realnumber {
protected:
    double a;
public:
    realnumber(double val) : a(val) {}
    virtual double absolute() const{ return abs(a);}
    virtual void print() const {
        std::cout<<std::fixed<<std::setprecision(4);
        std::cout<<"Реальное значение: "<<a<<"; Модуль числа: "<<absolute()<<std::endl;
    }
    virtual bool equal(const realnumber& other) const {
        if (typeid(*this) != typeid(other)) return false;
        return std::abs(a-other.a)<1e-9;
    }
    virtual ~realnumber() {}
};
class complexnumber : public realnumber {
protected:
    double i;
public:
    complexnumber(double a, double b) : realnumber(a), i(b) {}

    double absolute() const override{
        return sqrt(a*a + i*i);
    }
    void print() const override{
        realnumber::print();
        std::cout<<"Мнимая часть: "<<i<<"; Модуль комплексного числа: "<<absolute()<<std::endl;
    }
    bool equal(const realnumber& other) const override {
        if (typeid(*this) != typeid(other)) return false;
        const complexnumber& c = dynamic_cast<const complexnumber&>(other);
        return abs(a - c.a) < 1e-9 && std::abs(i - c.i) < 1e-9;
    }
};

struct Compare {
    bool operator()(const std::shared_ptr<realnumber>& l, const std::shared_ptr<realnumber>& r) const {
        if (l->absolute() != r->absolute()) {
            return l->absolute() < r->absolute();
        }
        return l.get() < r.get();
    }
};
struct Hash {
    size_t operator()(const std::shared_ptr<realnumber>& number) const {
        size_t h1 = std::hash<double>()(number->absolute());
        size_t h2 = std::hash<void*>()(number.get());
        return h1 ^ h2;
    }
};
struct Equal {
    bool operator()(const std::shared_ptr<realnumber>& l, const std::shared_ptr<realnumber>& r) {
        return l->equal(*r);
    }
};
int main() {
    std::set<std::shared_ptr<realnumber>, Compare> ordered_set;
    std::unordered_set<std::shared_ptr<realnumber>, Hash, Equal> unordered_set;

    std::ifstream input("input.txt");
    if (!input.is_open()) {
        std::cerr<<"Не удалось открыть файл"<<std::endl;
        return 1;
    }

    std::cout<<"Чтение данных из файла"<<std::endl;
    char t;
    double v1, v2;

    while (input >> t) {
        if (t == 'R' or t == 'r') {
            input>>v1;
            auto ptr = std::make_shared<realnumber>(v1);
            ordered_set.insert(ptr);
            unordered_set.insert(ptr);
        } else if (t = 'C' or t == 'c') {
            input >> v1 >> v2;
            auto ptr = std::make_shared<complexnumber>(v1, v2);
            ordered_set.insert(ptr);
            unordered_set.insert(ptr);
        }
    }
    input.close();

    std::cout<<"Упорядоченный набор: ";
    for (const auto& ptr : ordered_set) {
        ptr -> print();
        std::cout<<std::endl;
    }
    std::cout<<"Неупорядоченный набор: ";
    for (const auto& ptr : unordered_set) {
        ptr -> print();
        std::cout<<std::endl;
    }


    return 0;
}