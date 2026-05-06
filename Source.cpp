#include <iostream>
using namespace std;


class BankAccount {
protected:
    string name;
    double balance;

public:
    BankAccount(string n, double b) {
        name = n;
        balance = b;
    }

    virtual void display() {
        cout << "BANK ACCOUNT DETAILS";
        cout << "Name: " << name << endl;
        cout << "Balance: " << balance << endl;
    }

    virtual void monthlyUpdate() = 0;

    virtual ~BankAccount() {}
};



class Savings : public BankAccount {
private:
    double interestRate;

public:
    Savings(string n, double b, double r)
        : BankAccount(n, b) {
        interestRate = r;
    }

    void deposit(double amt) {
        balance = balance +amt;
    }

    void withdraw(double amt) {
        if (amt <= balance)
            balance = balance - amt;
    }

    void monthlyUpdate() override {
        cout << " SAVINGS ACCOUNT MONTHLY UPDATE";
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "\nInterest Added: " << interest << endl;
    }
    ~Savings()
    {
        cout << "saving account destructor called" << endl;
    }
};



class Current : public BankAccount {
    double overdraft;

public:
    Current(string n, double b, double o)
        : BankAccount(n, b) {
        overdraft = o;
    }

    void withdraw(double amt) {
        if (amt <= balance + overdraft)
            balance -= amt;
    }

    void monthlyUpdate() override {
        cout << " CURRENT ACCOUNT MONTHLY UPDATE";
        balance -= 200;
        cout << "\nService Charges Deducted\n";
    }
};



class Loan : public BankAccount {
    double loanAmount;

public:
    Loan(string n, double b, double l)
        : BankAccount(n, b) {
        loanAmount = l;
    }

    void payLoan(double amt) {
        loanAmount -= amt;
    }

    void display() override {
        cout << " LOAN ACCOUNT DETAILS";
        BankAccount::display();
        cout << "Loan Remaining: " << loanAmount << endl;
    }

    void monthlyUpdate() override {
        cout << " LOAN ACCOUNT MONTHLY UPDATE";
        loanAmount -= 1000;
        cout << "\nLoan Installment Paid\n";
    }
};
int main() {

    cout << "=================================\n";
    cout << " WELCOME TO BANK MANAGEMENT SYSTEM\n";
    cout << "=================================\n";

    string name;
    double balance, rate, overdraft, loan;

   
    cout << "\nEnter Savings Account Details\n";
    cout << "Name: ";
    cin >> name;
    cout << "Balance: ";
    cin >> balance;
    cout << "Interest Rate: ";
    cin >> rate;

    Savings s(name, balance, rate);

   
    cout << "\nEnter Current Account Details\n";
    cout << "Name: ";
    cin >> name;
    cout << "Balance: ";
    cin >> balance;
    cout << "Overdraft Limit: ";
    cin >> overdraft;

    Current c(name, balance, overdraft);
    cout << "\nEnter Loan Account Details\n";
    cout << "Name: ";
    cin >> name;
    cout << "Balance: ";
    cin >> balance;
    cout << "Loan Amount: ";
    cin >> loan;

    Loan l(name, balance, loan);

    BankAccount* b1 = &s;
    BankAccount* b2 = &c;
    BankAccount* b3 = &l;

    cout << "=================================";
    cout << " MONTHLY OPERATIONS START\n";
    cout << "=================================\n";

    b1->monthlyUpdate();
    b2->monthlyUpdate();
    b3->monthlyUpdate();

    cout << "=================================";
    cout << " FINAL ACCOUNT DETAILS";
    cout << "=================================";

    s.display();
    c.display();
    l.display();

    return 0;
}