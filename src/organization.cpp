#include "organization.h"
#include <sstream>
#include <algorithm>

namespace org {

// Address
Address::Address(const std::string& street, const std::string& city,
                 const std::string& country, const std::string& postalCode)
    : street_(street), city_(city), country_(country), postalCode_(postalCode) {}

std::string Address::fullAddress() const {
    std::ostringstream oss;
    oss << street_ << ", " << city_ << ", " << country_ << " " << postalCode_;
    return oss.str();
}

bool Address::isValid() const {
    return !street_.empty() && !city_.empty() &&
           !country_.empty() && !postalCode_.empty();
}

// Person
Person::Person(const std::string& name, int age) : name_(name), age_(age) {}

void Person::setAge(int age) {
    if (age > 0 && age < 150) {
        age_ = age;
    }
}

std::string Person::toString() const {
    std::ostringstream oss;
    oss << name_ << " (" << role() << ", age " << age_ << ")";
    return oss.str();
}

// Employee
Employee::Employee(const std::string& name, int age, const std::string& employeeId,
                   double salary)
    : Person(name, age), employeeId_(employeeId), salary_(salary) {}

void Employee::setSalary(double salary) {
    if (salary >= 0) {
        salary_ = salary;
    }
}

void Employee::setDepartment(Department* dept) {
    department_ = dept;
}

double Employee::annualCost() const {
    return salary_ * 12;
}

std::string Employee::toString() const {
    std::ostringstream oss;
    oss << name_ << " [" << employeeId_ << "] (" << role() << ")";
    if (department_) {
        oss << " - " << department_->name();
    }
    return oss.str();
}

double Employee::calculateBonus() const {
    return salary_ * 0.1;  // 10% default bonus
}

int Employee::vacationDays() const {
    return 15;  // Base vacation days
}

// Manager
Manager::Manager(const std::string& name, int age, const std::string& employeeId,
                 double salary, double bonusRate)
    : Employee(name, age, employeeId, salary), bonusRate_(bonusRate) {}

double Manager::annualCost() const {
    return Employee::annualCost() + calculateBonus();
}

double Manager::calculateBonus() const {
    return salary_ * bonusRate_;
}

int Manager::vacationDays() const {
    return 20;  // More vacation for managers
}

void Manager::addSubordinate(Employee* emp) {
    if (emp && emp != this) {
        subordinates_.push_back(emp);
    }
}

void Manager::removeSubordinate(const std::string& employeeId) {
    subordinates_.erase(
        std::remove_if(subordinates_.begin(), subordinates_.end(),
                       [&](Employee* e) { return e->employeeId() == employeeId; }),
        subordinates_.end());
}

double Manager::teamCost() const {
    double total = annualCost();
    for (const auto& emp : subordinates_) {
        total += emp->annualCost();
    }
    return total;
}

// Executive
Executive::Executive(const std::string& name, int age, const std::string& employeeId,
                     double salary, double bonusRate, double stockOptions)
    : Manager(name, age, employeeId, salary, bonusRate), stockOptions_(stockOptions) {}

double Executive::annualCost() const {
    return Manager::annualCost() + stockOptions_;
}

double Executive::calculateBonus() const {
    return Manager::calculateBonus() * 1.5;  // 50% extra bonus
}

int Executive::vacationDays() const {
    return 30;  // Most vacation for executives
}

void Executive::setStockOptions(double options) {
    if (options >= 0) {
        stockOptions_ = options;
    }
}

// Contractor
Contractor::Contractor(const std::string& name, int age, double hourlyRate, int hours)
    : Person(name, age), hourlyRate_(hourlyRate), contractedHours_(hours) {}

double Contractor::annualCost() const {
    return hourlyRate_ * contractedHours_;
}

// Department
Department::Department(const std::string& name, const std::string& code)
    : name_(name), code_(code) {}

void Department::addEmployee(std::shared_ptr<Employee> emp) {
    if (emp) {
        emp->setDepartment(this);
        employees_.push_back(emp);
    }
}

void Department::removeEmployee(const std::string& employeeId) {
    employees_.erase(
        std::remove_if(employees_.begin(), employees_.end(),
                       [&](const std::shared_ptr<Employee>& e) {
                           return e->employeeId() == employeeId;
                       }),
        employees_.end());
}

std::shared_ptr<Employee> Department::findEmployee(const std::string& employeeId) const {
    for (const auto& emp : employees_) {
        if (emp->employeeId() == employeeId) {
            return emp;
        }
    }
    return nullptr;
}

void Department::setManager(Manager* mgr) {
    manager_ = mgr;
}

double Department::totalSalary() const {
    double total = 0;
    for (const auto& emp : employees_) {
        total += emp->salary();
    }
    return total;
}

double Department::averageSalary() const {
    if (employees_.empty()) return 0;
    return totalSalary() / employees_.size();
}

// Company
Company::Company(const std::string& name, const Address& headquarters)
    : name_(name), headquarters_(headquarters) {}

void Company::addDepartment(std::unique_ptr<Department> dept) {
    if (dept) {
        departments_.push_back(std::move(dept));
    }
}

Department* Company::getDepartment(const std::string& code) const {
    for (const auto& dept : departments_) {
        if (dept->code() == code) {
            return dept.get();
        }
    }
    return nullptr;
}

void Company::removeDepartment(const std::string& code) {
    departments_.erase(
        std::remove_if(departments_.begin(), departments_.end(),
                       [&](const std::unique_ptr<Department>& d) {
                           return d->code() == code;
                       }),
        departments_.end());
}

size_t Company::totalEmployees() const {
    size_t total = 0;
    for (const auto& dept : departments_) {
        total += dept->employeeCount();
    }
    return total;
}

double Company::totalPayroll() const {
    double total = 0;
    for (const auto& dept : departments_) {
        total += dept->totalSalary() * 12;
    }
    return total;
}

std::vector<Employee*> Company::findEmployeesByRole(const std::string& role) const {
    std::vector<Employee*> results;
    for (const auto& dept : departments_) {
        for (const auto& emp : dept->employees()) {
            if (emp->role() == role) {
                results.push_back(emp.get());
            }
        }
    }
    return results;
}

std::vector<Employee*> Company::findEmployeesBySalaryRange(double min, double max) const {
    std::vector<Employee*> results;
    for (const auto& dept : departments_) {
        for (const auto& emp : dept->employees()) {
            double salary = emp->salary();
            if (salary >= min && salary <= max) {
                results.push_back(emp.get());
            }
        }
    }
    return results;
}

}  // namespace org
