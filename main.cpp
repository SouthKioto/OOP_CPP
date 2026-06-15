#include <iostream>
#include <vector>

class IReportable {
public:
  virtual std::string getReport() const = 0;
};

class EmployeeException : public std::runtime_error {
public:
  explicit EmployeeException(const std::string &msg)
      : std::runtime_error(msg) {}
};

class InvalidSalaryException : public EmployeeException {
public:
  explicit InvalidSalaryException()
      : EmployeeException("Pensja nie moze byc mniejsza niz 4000") {}

  // opcjonalnie - z własną wiadomością
  explicit InvalidSalaryException(const std::string &msg)
      : EmployeeException(msg) {}
};

class Task {
public:
  std::string description;
  int priority;

  Task(std::string description, int priority)
      : description(description), priority(priority) {};
};

class Employee : public IReportable {
private:
  static int active_instances;

protected:
  const int id;
  std::string name;

public:
  std::vector<Task *> tasks;

  Employee(const int id, std::string name) : id(id), name(name) {
    active_instances++;
  }

  virtual ~Employee() {
    for (Task *t : tasks)
      delete t;
    std::cout << "Destruktor Employee\n";
  }

  // virtual ~Employee() = default;

  static int get_active_instances() { return active_instances; }

  // virtual void display() { std::cout << id << ". " << name << std::endl; }
  virtual void display() const = 0;

  virtual void calculate_salary() const = 0;

  virtual void assignTask(const std::string &desc, int prio) {
    Task *newTask = new Task(desc, prio);
    tasks.push_back(newTask);
  };
};

class Manager final : public Employee {
private:
  double salary;
  float bonus_percentage;

public:
  Manager(const int id, std::string name, double salary, float bonus_percentage)
      : Employee(id, name), salary(salary), bonus_percentage(bonus_percentage) {
    if (salary < 4000) {
      throw InvalidSalaryException("Pensja " + std::to_string(salary) +
                                   " jest za niska");
    }
  }

  ~Manager() { std::cout << "Destruktor Manager\n"; }

  // Manager::display() - z listą zadań
  void display() const override {
    std::cout << id << ". " << name << " (bonus: " << bonus_percentage
              << "%)\n";
    if (tasks.empty()) {
      std::cout << "  Brak zadań\n";
    } else {
      for (const Task *t : tasks) {
        std::cout << "  [" << t->priority << "] " << t->description << "\n";
      }
    }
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

  // Developer::display() - analogicznie
  void display() const override {
    std::cout << id << ". " << name << " (bonus: " << bonus_percentage
              << "%)\n";
    if (tasks.empty()) {
      std::cout << "  Brak zadań\n";
    } else {
      for (const Task *t : tasks) {
        std::cout << "  [" << t->priority << "] " << t->description << "\n";
      }
    }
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

template <typename T> T znajdzWiekszy(T a, T b) {
  if (a > b) {
    return a;
  }
  return b;
}

double podziel(double licznik, double mianownik) {
  if (mianownik <= 0) {
    throw std::invalid_argument("Mianownik nie moze byc mniejszy lub rowny 0");
  } else {
    return licznik / mianownik;
  }
}

class Vector2D {
public:
  double x;
  double y;

  Vector2D() {};
  Vector2D(double x, double y) : x(x), y(y) {};

  Vector2D operator+(const Vector2D &other) const {
    Vector2D result;
    result.x = this->x + other.x;
    result.y = this->y + other.y;
    return result;
  }

  Vector2D operator-(const Vector2D &other) const {
    Vector2D result;
    result.x = this->x - other.x;
    result.y = this->y - other.y;
    return result;
  }

  bool operator==(const Vector2D &other) const {
    return this->x == other.x && this->y == other.y;
  }

  bool operator!=(const Vector2D &other) const { return !(*this == other); }

  friend std::ostream &operator<<(std::ostream &out, Vector2D vector) {
    return out << "[" << vector.x << ", " << vector.y << "]";
  }

  void display() const {
    std::cout << "[" << x << "," << y << "]" << std::endl;
  }
};

/*
template <typename T> class Box {
private:
  T value;

public:
  Box(T value) : value(std::move(value)) {};

  void setValue(T value) { this->value = std::move(value); }
  T getValue() const { return value; }
};
*/

template <typename T> class Box {
private:
  T value;

public:
  Box(T value);
  void setValue(T value);
  T getValue() const;
};

template <typename T> Box<T>::Box(T value) : value(std::move(value)) {}

template <typename T> void Box<T>::setValue(T value) {
  this->value = std::move(value);
}

template <typename T> T Box<T>::getValue() const { return value; }

template <> class Box<bool> {
private:
  bool value;

public:
  Box(bool value);
  void setValue(bool value);
  bool getValue() const;
  std::string getStatus() const;
};

Box<bool>::Box(bool value) : value(value) {}

void Box<bool>::setValue(bool value) { this->value = value; }

bool Box<bool>::getValue() const { return value; }

std::string Box<bool>::getStatus() const { return value ? "TAK" : "NIE"; }

template <typename T, int size> class StaticArray {
private:
  T data[size];

public:
  void set(int index, T value) { data[index] == value; }

  int getSize() const { return size; }
  T get(int index) const { return data[index]; }
};

template <typename T> class SimpleContainer {
private:
  T value;

public:
  T getValue() const noexcept { return this->value; }
  void checkAndSet(T val) {
    if (val < 0) {
      throw std::out_of_range("Wartosc nie moze byc mniejsza od zero");
    } else {
      this->value = val;
    }
  }
};

template <typename T> void safe_call(T obj) {
  if constexpr (noexcept(obj.getValue())) {
    std::cout << "getValue() jest bezpieczne (noexcept)" << std::endl;
  } else {
    std::cout << "getValue() moze rzucic wyjatek" << std::endl;
  }
  std::cout << obj.getValue() << std::endl;
}

template <typename T> class SafeArray {
private:
  T *data;
  int size;

public:
  SafeArray(int size) : size(size) { data = new T[size]; }

  ~SafeArray() { delete[] data; }

  T &operator[](int index) {
    if (index < 0 || index >= size) {
      throw std::out_of_range("Indeks " + std::to_string(index) +
                              " poza zakresem [0, " + std::to_string(size - 1) +
                              "]");
    }
    return data[index];
  }

  const T &operator[](int index) const {
    if (index < 0 || index >= size) {
      throw std::out_of_range("Indeks " + std::to_string(index) +
                              " poza zakresem [0, " + std::to_string(size - 1) +
                              "]");
    }
    return data[index];
  }

  int getSize() const noexcept { return size; }
};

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

  std::vector<std::string> undefinedTasks = {
      "Przeliczenie plac", "Zatrudnienie pracownikow", "Naprawa bazy danych",
      "Zrobienie backupow"};

  int i = 0;
  for (Employee *emp : staff) {
    emp->assignTask(undefinedTasks[i], 200);
    i++;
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

  std::cout << znajdzWiekszy(123, 321) << std::endl;
  std::cout << znajdzWiekszy(123.04, 21.05) << std::endl;
  std::cout << znajdzWiekszy("123.04", "21.05") << std::endl;

  try {
    std::cout << podziel(1, 2) << std::endl;
  } catch (std::invalid_argument e) {
    std::cout << e.what() << std::endl;
  }

  try {
    std::cout << podziel(1, 0) << std::endl;
  } catch (std::invalid_argument e) {
    std::cout << e.what() << std::endl;
  }

  try {
    Manager *m = new Manager(1, "Test", 100, 10.0);
  } catch (const InvalidSalaryException &e) {
    std::cout << "Blad salary: " << e.what() << std::endl;
  } catch (const EmployeeException &e) {
    std::cout << "Blad pracownika: " << e.what() << std::endl;
  }

  Vector2D v1(20.64, 40.59);
  Vector2D v2(40.42, 100.05);

  Vector2D dodawanie = v1 + v2;
  Vector2D odejmowanie = v1 - v2;

  dodawanie.display();
  odejmowanie.display();

  Vector2D v3(20.64, 40.59);
  Vector2D v4(20.64, 40.59);
  Vector2D v5(40.42, 100.05);

  bool equ1 = v3 == v4; // INFO: true
  bool equ2 = v3 == v5; // INFO: false

  std::cout << "equ1: " << equ1 << " \n" << "equ2: " << equ2 << std::endl;

  std::cout << v5 << " + " << v3 << " = " << (v5 + v3) << std::endl;

  Box<int> box1(200);
  Box<std::string> box2("Siema");

  std::cout << box1.getValue() << std::endl;
  std::cout << box2.getValue() << std::endl;

  box1.setValue(400);
  box2.setValue("Czesc");

  std::cout << box1.getValue() << std::endl;
  std::cout << box2.getValue() << std::endl;

  StaticArray<int, 5> s_arr1;
  StaticArray<double, 10> s_arr2;

  std::cout << "arr1: " << s_arr1.getSize() << ", "
            << "arr2: " << s_arr2.getSize() << std::endl;

  Box<bool> box3(true);
  std::cout << box3.getValue() << std::endl;
  std::cout << box3.getStatus() << std::endl; // INFO: TAK
  box3.setValue(false);
  std::cout << box3.getStatus() << std::endl; // INFO: NIE

  SimpleContainer<int> sc;
  sc.checkAndSet(42);

  std::cout << std::boolalpha;
  std::cout << "getValue noexcept: " << noexcept(sc.getValue())
            << std::endl; // true
  std::cout << "checkAndSet noexcept: " << noexcept(sc.checkAndSet(1))
            << std::endl; // false

  safe_call(sc);

  try {
    sc.checkAndSet(-5);
  } catch (const std::out_of_range &e) {
    std::cout << "Wyjatek: " << e.what() << std::endl;
  }

  SafeArray<std::string> arr(3);
  arr[0] = "Ala";
  arr[1] = "ma";
  arr[2] = "kota";

  for (int i = 0; i < arr.getSize(); i++) {
    std::cout << arr[i] << " ";
  }
  std::cout << std::endl;

  try {
    std::cout << arr[-1] << std::endl;
  } catch (const std::out_of_range &e) {
    std::cout << "Wyjatek: " << e.what() << std::endl;
  }

  try {
    std::cout << arr[10] << std::endl;
  } catch (const std::out_of_range &e) {
    std::cout << "Wyjatek: " << e.what() << std::endl;
  }

  return 0;
}
