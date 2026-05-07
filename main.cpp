#include <iostream>

class IReportable {
public:
  virtual std::string getReport() const = 0;
};

class Employee : public IReportable {
private:
  static int active_instances;

protected:
  const int id;
  std::string name;

public:
  Employee(const int id, std::string name) : id(id), name(name) {
    active_instances++;
  }

  virtual ~Employee() { std::cout << "Destruktor Employee\n"; }

  // virtual ~Employee() = default;

  static int get_active_instances() { return active_instances; }

  // virtual void display() { std::cout << id << ". " << name << std::endl; }
  virtual void display() const = 0;

  virtual void calculate_salary() const = 0;
};

class Manager final : public Employee {
private:
  double salary;
  float bonus_percentage;

public:
  Manager(const int id, std::string name, double salary, float bonus_percentage)
      : Employee(id, name), salary(salary), bonus_percentage(bonus_percentage) {
  }

  ~Manager() { std::cout << "Destruktor Manager\n"; }

  void display() const override {
    std::cout << id << ". " << name << " " << bonus_percentage << std::endl;
  }

  void calculate_salary() const override final {

    double result = salary + (salary * (bonus_percentage / 100));

    std::cout << "Pensja " << name << ": " << result << std::endl;
  }

  std::string getReport() const override {
    std::string data =
        "Raport:\nImie: " + name + "\nPensja: " + std::to_string(salary);
    return data;
  }

  void sheduleMeeting() const { std::cout << "sheduleMeeting" << std::endl; };
};

/*
class CEO : Manager { // BUG: Base 'Manager' is marked 'final' clang
                      // (class_marked_final_used_as_base) [51, 13]
public:
  void calculate_salary() const override {
  } // BUG: Only virtual member functions can be marked 'override' (fix
    // available)
};

*/

class Developer : public Employee {
private:
  double salary;
  float bonus_percentage;

public:
  Developer(int id, std::string name, double salary, float bonus_percentage)
      : Employee(id, name), salary(salary), bonus_percentage(bonus_percentage) {
  }

  void display() const override {
    std::cout << id << ". " << name << " " << bonus_percentage << std::endl;
  }

  void calculate_salary() const override final {
    double result = salary + (salary * (bonus_percentage / 100));

    std::cout << "Pensja " << name << ": " << result << std::endl;
  }

  std::string getReport() const override {
    std::string data =
        "Raport:\nImie: " + name + "\nPensja: " + std::to_string(salary);

    return data;
  }
};

class Window {
public:
  int widht;
  int height;
  std::string title;

  Window(int widht, int height, std::string title) {
    this->widht = widht;
    this->height = height;
    this->title = title;
  }

  Window(int widht, int height) : Window(widht, height, "Untitled") {}

  Window() : Window(800, 900, "Untitled") {}
};

class Buffer {
public:
  int *data;
  int size;

  Buffer(int size) {
    this->data = new int[size];
    std::cout << "Allocated: " << std::to_string(size) << std::endl;
  }

  ~Buffer() {
    delete[] data;
    std::cout << "Deallocated" << std::endl;
  }
};

int Employee::active_instances = 0;

void printReport(const IReportable &obj) {
  std::cout << obj.getReport() << std::endl;
}

int main() {
  std::cout << "Hello world" << std::endl;

  // Employee *emp = new Employee(1, "Jan");

  Window *window = new Window();
  Window *window1 = new Window(200, 300);
  Window *window2 = new Window(400, 500, "Paint");

  std::cout << window->title << std::endl;
  std::cout << window1->title << std::endl;
  std::cout << window2->title << std::endl;

  std::cout << "Start" << std::endl;
  {
    Buffer buffer(20);
  }
  std::cout << "Stop" << std::endl;

  /* INFO: zmiana na virtual - nie można tworzyc obiektow Employee
   {
    Employee emp1(1, "Jan");
    std::cout << std::to_string(Employee::get_active_instances()) << std::endl;

    Employee emp2(2, "Jan");
    std::cout << std::to_string(Employee::get_active_instances()) << std::endl;

    Employee emp3(3, "Jan");
    std::cout << std::to_string(Employee::get_active_instances()) << std::endl;
  }

  {
    Manager manager(1, "Damian", 24.6);
    manager.display();
  }

  Employee *empl_arr[2];
  Employee *emp = new Employee(1, "Jan");
  Manager *mnr = new Manager(1, "Daniel", 15.5);

  empl_arr[0] = emp;
  empl_arr[1] = mnr;

  for (Employee *elem : empl_arr) {
    elem->display();
    delete elem;
  }*/

  Manager *mng = new Manager(1, "Daniel", 8000, 15.5);
  mng->display();
  mng->calculate_salary();
  delete mng;

  Employee *emp = new Manager(2, "Magda", 5000, 14.6);
  delete emp;

  std::cout << std::endl;

  std::vector<Employee *> staff;
  Manager *mng1 = new Manager(1, "Anna", 9000, 12.2);
  staff.push_back(mng1);

  Manager *mng2 = new Manager(2, "Piotr", 8000, 14.1);
  staff.push_back(mng2);

  Developer *dev1 = new Developer(1, "Grzegorz", 10000, 5.5);
  staff.push_back(dev1);

  Developer *dev2 = new Developer(2, "Piotr", 5000, 2.5);
  staff.push_back(dev2);

  for (Employee *emp : staff) {
    emp->display();
    emp->calculate_salary();
    printReport(*emp);

    std::cout << std::endl;

    Manager *mng_check = dynamic_cast<Manager *>(emp);
    if (mng_check != nullptr) {
      mng_check->sheduleMeeting();
    } else {
      std::cout << "To nie jest manager" << std::endl;
    }
    delete emp;

    std::cout << std::endl;
  }

  return 0;
}
