#ifndef ORGANIZATION_H
#define ORGANIZATION_H

#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace org {

// Forward declarations
class Department;
class Company;

// Address class for composition
class Address {
public:
    Address(const std::string& street, const std::string& city,
            const std::string& country, const std::string& postalCode);

    std::string street() const { return street_; }
    std::string city() const { return city_; }
    std::string country() const { return country_; }
    std::string postalCode() const { return postalCode_; }

    std::string fullAddress() const;
    bool isValid() const;

private:
    std::string street_;
    std::string city_;
    std::string country_;
    std::string postalCode_;
};

// Abstract base class - Person
class Person {
public:
    Person(const std::string& name, int age);
    virtual ~Person() = default;

    std::string name() const { return name_; }
    int age() const { return age_; }
    void setAge(int age);

    virtual std::string role() const = 0;
    virtual double annualCost() const = 0;
    virtual std::string toString() const;

protected:
    std::string name_;
    int age_;
};

// Employee - inherits from Person
class Employee : public Person {
public:
    Employee(const std::string& name, int age, const std::string& employeeId,
             double salary);

    std::string employeeId() const { return employeeId_; }
    double salary() const { return salary_; }
    void setSalary(double salary);
    void setDepartment(Department* dept);
    Department* department() const { return department_; }

    std::string role() const override { return "Employee"; }
    double annualCost() const override;
    std::string toString() const override;

    virtual double calculateBonus() const;
    virtual int vacationDays() const;

protected:
    std::string employeeId_;
    double salary_;
    Department* department_ = nullptr;  // Association (weak reference)
};

// Manager - inherits from Employee
class Manager : public Employee {
public:
    Manager(const std::string& name, int age, const std::string& employeeId,
            double salary, double bonusRate);

    std::string role() const override { return "Manager"; }
    double annualCost() const override;
    double calculateBonus() const override;
    int vacationDays() const override;

    void addSubordinate(Employee* emp);
    void removeSubordinate(const std::string& employeeId);
    std::vector<Employee*> subordinates() const { return subordinates_; }
    int teamSize() const { return subordinates_.size(); }

    double teamCost() const;

private:
    double bonusRate_;
    std::vector<Employee*> subordinates_;  // Aggregation
};

// Executive - inherits from Manager
class Executive : public Manager {
public:
    Executive(const std::string& name, int age, const std::string& employeeId,
              double salary, double bonusRate, double stockOptions);

    std::string role() const override { return "Executive"; }
    double annualCost() const override;
    double calculateBonus() const override;
    int vacationDays() const override;

    double stockOptions() const { return stockOptions_; }
    void setStockOptions(double options);

private:
    double stockOptions_;
};

// Contractor - inherits from Person (not Employee)
class Contractor : public Person {
public:
    Contractor(const std::string& name, int age, double hourlyRate, int hours);

    std::string role() const override { return "Contractor"; }
    double annualCost() const override;

    double hourlyRate() const { return hourlyRate_; }
    int contractedHours() const { return contractedHours_; }

private:
    double hourlyRate_;
    int contractedHours_;
};

// Department - aggregation of Employees
class Department {
public:
    Department(const std::string& name, const std::string& code);

    std::string name() const { return name_; }
    std::string code() const { return code_; }

    void addEmployee(std::shared_ptr<Employee> emp);
    void removeEmployee(const std::string& employeeId);
    std::shared_ptr<Employee> findEmployee(const std::string& employeeId) const;

    void setManager(Manager* mgr);
    Manager* manager() const { return manager_; }

    size_t employeeCount() const { return employees_.size(); }
    double totalSalary() const;
    double averageSalary() const;

    std::vector<std::shared_ptr<Employee>> employees() const { return employees_; }

private:
    std::string name_;
    std::string code_;
    Manager* manager_ = nullptr;
    std::vector<std::shared_ptr<Employee>> employees_;  // Aggregation
};

// Company - composition of Departments
class Company {
public:
    Company(const std::string& name, const Address& headquarters);

    std::string name() const { return name_; }
    const Address& headquarters() const { return headquarters_; }

    void addDepartment(std::unique_ptr<Department> dept);
    Department* getDepartment(const std::string& code) const;
    void removeDepartment(const std::string& code);

    size_t departmentCount() const { return departments_.size(); }
    size_t totalEmployees() const;
    double totalPayroll() const;

    // Find employees across all departments
    std::vector<Employee*> findEmployeesByRole(const std::string& role) const;
    std::vector<Employee*> findEmployeesBySalaryRange(double min, double max) const;

private:
    std::string name_;
    Address headquarters_;  // Composition
    std::vector<std::unique_ptr<Department>> departments_;  // Composition
};

// Template class - Repository pattern
template<typename T>
class Repository {
public:
    void add(std::shared_ptr<T> item) {
        items_.push_back(item);
    }

    void remove(size_t index) {
        if (index < items_.size()) {
            items_.erase(items_.begin() + index);
        }
    }

    std::shared_ptr<T> get(size_t index) const {
        return index < items_.size() ? items_[index] : nullptr;
    }

    size_t count() const { return items_.size(); }

    std::vector<std::shared_ptr<T>> findAll(
        std::function<bool(const T&)> predicate) const {
        std::vector<std::shared_ptr<T>> results;
        for (const auto& item : items_) {
            if (predicate(*item)) {
                results.push_back(item);
            }
        }
        return results;
    }

private:
    std::vector<std::shared_ptr<T>> items_;
};

}  // namespace org

#endif  // ORGANIZATION_H
