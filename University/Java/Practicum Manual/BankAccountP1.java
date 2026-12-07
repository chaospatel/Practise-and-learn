public class BankAccountP1 {
    String accountHolderName;
    int accountNumber;
    String accountType;
    double accountBalance;

    BankAccountP1(String name, int number, String type, double balance) {
        accountHolderName = name;
        accountNumber = number;
        accountType = type;
        accountBalance = balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            accountBalance = accountBalance + amount;
            System.out.println("Amount deposited: " + amount);
            System.out.println("Current balance: " + accountBalance);
        } else {
            System.out.println("Deposit amount should be greater than zero.");
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            System.out.println("Withdrawal amount should be greater than zero.");
        } else if (amount <= accountBalance) {
            accountBalance = accountBalance - amount;
            System.out.println("Amount withdrawn: " + amount);
            System.out.println("Current balance: " + accountBalance);
        } else {
            System.out.println("Insufficient Balance");
        }
    }

    void balanceEnquiry() {
        System.out.println("Account balance: " + accountBalance);
    }

    public static void main(String[] args) {
        BankAccountP1 account =
                new BankAccountP1("Ravi", 1001, "Savings", 10000);

        System.out.println("Account Holder: " + account.accountHolderName);
        System.out.println("Account Number: " + account.accountNumber);
        System.out.println("Account Type: " + account.accountType);
        account.balanceEnquiry();

        account.deposit(5000);
        account.withdraw(3000);
        account.balanceEnquiry();

        account.withdraw(12000);
        account.balanceEnquiry();

        account.deposit(0);
        account.deposit(-500);
        account.withdraw(0);

        BankAccountP1 secondAccount =
                new BankAccountP1("Maya", 1002, "Savings", 10000);

        secondAccount.withdraw(15000);
        secondAccount.balanceEnquiry();
    }
}