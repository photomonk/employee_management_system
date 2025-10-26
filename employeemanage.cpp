#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;

// Base class for an employee
class EmployeeBase {
protected:
    int emp_id;
    string emp_name;
    double emp_b_salary;
    double da;
    double hra{800.0};
    double income_tax;
    double net_salary;

public:
    EmployeeBase(int id, const string& name, double basic)
        : emp_id(id), emp_name(name), emp_b_salary(basic), da(0), income_tax(0), net_salary(0) {}

    virtual ~EmployeeBase() = default;

    // Pure virtual function
    virtual void calculateSalary() = 0;

    // Virtual show function
    virtual void show() const {
        cout << fixed << setprecision(2);
        cout << "\nEmployee ID: " << emp_id << "\n";
        cout << "Name: " << emp_name << "\n";
        cout << "Basic Salary: $" << emp_b_salary << "\n";
        cout << "DA: $" << da << "  HRA: $" << hra << "\n";
        cout << "Income Tax: $" << income_tax << "\n";
        cout << "Net Salary: $" << net_salary << "\n";
    }

    // Getters for file operations
    int getEmpId() const { return emp_id; }
    string getEmpName() const { return emp_name; }
    double getNetSalary() const { return net_salary; }
    double getIncomeTax() const { return income_tax; }
    virtual string getEmployeeType() const = 0;

    // Virtual function to convert employee data to string for file storage
    virtual string toString() const {
        ostringstream oss;
        oss << fixed << setprecision(2);
        oss << emp_id << "," << emp_name << "," << emp_b_salary << "," 
            << da << "," << hra << "," << income_tax << "," << net_salary;
        return oss.str();
    }

    friend void generateTaxReport(const EmployeeBase& e);
};

// Full-time employee
class FullTimeEmployee : public EmployeeBase {
public:
    FullTimeEmployee(int id, const string& name, double basic)
        : EmployeeBase(id, name, basic) {}

    FullTimeEmployee(const vector<string>& tokens) 
        : EmployeeBase(stoi(tokens[0]), tokens[1], stod(tokens[2])) {
        da = stod(tokens[3]);
        hra = stod(tokens[4]);
        income_tax = stod(tokens[5]);
        net_salary = stod(tokens[6]);
    }

    void calculateSalary() override {
        if (emp_b_salary < 0) throw invalid_argument("Basic salary cannot be negative");
        da = 0.25 * emp_b_salary;
        income_tax = 0.15 * emp_b_salary;
        net_salary = emp_b_salary + da + hra - income_tax;
    }

    void show() const override {
        cout << "[Full-time Employee]";
        EmployeeBase::show();
    }

    string getEmployeeType() const override { return "Full-time"; }

    string toString() const override {
        return "FULLTIME," + EmployeeBase::toString();
    }
};

// Part-time employee
class PartTimeEmployee : public EmployeeBase {
public:
    PartTimeEmployee(int id, const string& name, double basic)
        : EmployeeBase(id, name, basic) {}

    PartTimeEmployee(const vector<string>& tokens) 
        : EmployeeBase(stoi(tokens[0]), tokens[1], stod(tokens[2])) {
        da = stod(tokens[3]);
        hra = stod(tokens[4]);
        income_tax = stod(tokens[5]);
        net_salary = stod(tokens[6]);
    }

    void calculateSalary() override {
        if (emp_b_salary < 0) throw invalid_argument("Basic salary cannot be negative");
        da = 0.10 * emp_b_salary;
        income_tax = 0.10 * emp_b_salary;
        hra = 0.0;
        net_salary = emp_b_salary + da + hra - income_tax;
    }

    void show() const override {
        cout << "[Part-time Employee]";
        EmployeeBase::show();
    }

    string getEmployeeType() const override { return "Part-time"; }

    string toString() const override {
        return "PARTTIME," + EmployeeBase::toString();
    }
};

// File Handler Class
class EmployeeFileHandler {
private:
    string filename;

public:
    EmployeeFileHandler(const string& file = "employees.dat") : filename(file) {}

    void saveEmployees(const vector<unique_ptr<EmployeeBase>>& employees) {
        ofstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Cannot open file for writing: " + filename);
        }

        file << "Employee Data Storage - Created: " << getCurrentDateTime() << "\n";
        for (const auto& emp : employees) {
            file << emp->toString() << "\n";
        }
        file.close();
        cout << "\nEmployee data saved to " << filename << endl;
    }

    vector<unique_ptr<EmployeeBase>> loadEmployees() {
        vector<unique_ptr<EmployeeBase>> employees;
        ifstream file(filename);
        
        if (!file.is_open()) {
            cout << "No existing data file found. Starting fresh.\n";
            return employees;
        }

        string line;
        // Skip header line
        getline(file, line);
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            vector<string> tokens = splitString(line, ',');
            if (tokens.size() >= 8) {
                string type = tokens[0];
                vector<string> dataTokens(tokens.begin() + 1, tokens.end());
                
                try {
                    if (type == "FULLTIME") {
                        employees.push_back(make_unique<FullTimeEmployee>(dataTokens));
                    } else if (type == "PARTTIME") {
                        employees.push_back(make_unique<PartTimeEmployee>(dataTokens));
                    }
                } catch (const exception& e) {
                    cerr << "Error loading employee data: " << e.what() << endl;
                }
            }
        }
        file.close();
        cout << "Loaded " << employees.size() << " employees from file.\n";
        return employees;
    }

    void generateSalaryReport(const vector<unique_ptr<EmployeeBase>>& employees) {
        string reportFile = "salary_report_" + getCurrentDate() + ".txt";
        ofstream file(reportFile);
        
        if (!file.is_open()) {
            throw runtime_error("Cannot create report file");
        }

        file << "SALARY REPORT\n";
        file << "Generated on: " << getCurrentDateTime() << "\n";
        file << "==========================================\n\n";

        double totalSalary = 0, totalTax = 0;
        
        for (const auto& emp : employees) {
            file << "ID: " << emp->getEmpId() << " | Name: " << emp->getEmpName() 
                 << " | Type: " << emp->getEmployeeType() 
                 << " | Net Salary: $" << fixed << setprecision(2) << emp->getNetSalary()
                 << " | Tax: $" << emp->getIncomeTax() << "\n";
            totalSalary += emp->getNetSalary();
            totalTax += emp->getIncomeTax();
        }

        file << "\n==========================================\n";
        file << "TOTAL NET SALARY: $" << totalSalary << "\n";
        file << "TOTAL TAX: $" << totalTax << "\n";
        file << "AVERAGE SALARY: $" << (employees.empty() ? 0 : totalSalary/employees.size()) << "\n";
        file.close();

        cout << "Salary report generated: " << reportFile << endl;
    }

private:
    vector<string> splitString(const string& str, char delimiter) {
        vector<string> tokens;
        string token;
        istringstream tokenStream(str);
        while (getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    string getCurrentDateTime() {
        time_t now = time(0);
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return string(buf);
    }

    string getCurrentDate() {
        time_t now = time(0);
        char buf[80];
        strftime(buf, sizeof(buf), "%Y%m%d", localtime(&now));
        return string(buf);
    }
};

// Friend function
void generateTaxReport(const EmployeeBase& e) {
    cout << "\n--- Tax Report ---\n";
    cout << "Employee: " << e.emp_name << " (ID: " << e.emp_id << ")\n";
    cout << "Monthly Income Tax: $" << e.income_tax << "\n";
    cout << "Annual Income Tax: $" << e.income_tax * 12 << "\n";
    cout << "-----------------------------------------\n";
}

// Main application class
class EmployeeManagementSystem {
private:
    vector<unique_ptr<EmployeeBase>> employees;
    EmployeeFileHandler fileHandler;

public:
    void run() {
        try {
            loadExistingData();
            mainMenu();
        } catch (const exception& e) {
            cerr << "System error: " << e.what() << endl;
        }
    }

private:
    void loadExistingData() {
        employees = fileHandler.loadEmployees();
    }

    void mainMenu() {
        int choice;
        do {
            cout << "\n=== EMPLOYEE MANAGEMENT SYSTEM ===" << endl;
            cout << "1. Add New Employee" << endl;
            cout << "2. Display All Employees" << endl;
            cout << "3. Generate Salary Report" << endl;
            cout << "4. Generate Tax Reports" << endl;
            cout << "5. Save Data" << endl;
            cout << "6. Exit" << endl;
            cout << "Enter your choice: ";
            
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Please enter a number.\n";
                continue;
            }

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: displayEmployees(); break;
                case 3: generateReports(); break;
                case 4: generateAllTaxReports(); break;
                case 5: saveData(); break;
                case 6: exitSystem(); break;
                default: cout << "Invalid choice! Try again.\n";
            }
        } while (choice != 6);
    }

    void addEmployee() {
        try {
            cout << "\nEmployee type (1=Full-time, 2=Part-time): ";
            int type;
            if (!(cin >> type)) throw runtime_error("Invalid type");
            cin.ignore();

            int id; string name; double basic;
            cout << "Enter employee id: ";
            if (!(cin >> id)) throw runtime_error("Invalid id");
            cin.ignore();
            
            // Check for duplicate ID
            for (const auto& emp : employees) {
                if (emp->getEmpId() == id) {
                    cout << "Error: Employee ID already exists!\n";
                    return;
                }
            }

            cout << "Enter employee name: ";
            getline(cin, name);
            cout << "Enter basic salary: ";
            if (!(cin >> basic) || basic < 0) throw runtime_error("Invalid salary");

            unique_ptr<EmployeeBase> newEmp;
            if (type == 1) {
                newEmp = make_unique<FullTimeEmployee>(id, name, basic);
            } else if (type == 2) {
                newEmp = make_unique<PartTimeEmployee>(id, name, basic);
            } else {
                throw invalid_argument("Unknown employee type");
            }

            newEmp->calculateSalary();
            employees.push_back(move(newEmp));
            cout << "Employee added successfully!\n";

        } catch (const exception& e) {
            cerr << "Error adding employee: " << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    void displayEmployees() {
        if (employees.empty()) {
            cout << "No employees to display.\n";
            return;
        }

        cout << "\n=== EMPLOYEE LIST ===\n";
        for (const auto& emp : employees) {
            emp->show();
            cout << "------------------------\n";
        }
    }

    void generateReports() {
        if (employees.empty()) {
            cout << "No employees to generate reports.\n";
            return;
        }
        fileHandler.generateSalaryReport(employees);
    }

    void generateAllTaxReports() {
        if (employees.empty()) {
            cout << "No employees for tax reports.\n";
            return;
        }
        for (const auto& emp : employees) {
            generateTaxReport(*emp);
        }
    }

    void saveData() {
        if (employees.empty()) {
            cout << "No data to save.\n";
            return;
        }
        fileHandler.saveEmployees(employees);
    }

    void exitSystem() {
        cout << "\nExiting system...\n";
        if (!employees.empty()) {
            char save;
            cout << "Save data before exiting? (y/n): ";
            cin >> save;
            if (tolower(save) == 'y') {
                saveData();
            }
        }
        cout << "Goodbye!\n";
    }
};

int main() {
    EmployeeManagementSystem system;
    system.run();
    return 0;
}