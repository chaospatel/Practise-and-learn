import java.util.Scanner;

class InsufficientBalanceException extends Exception {
    public InsufficientBalanceException(String message) {
        super(message);
    }
}

class Account {
    String accountHolderName;
    double accountBalance;

    Account(String accountHolderName, double accountBalance) {
        this.accountHolderName = accountHolderName;
        this.accountBalance = accountBalance;
    }

    void withdraw(double amount) throws InsufficientBalanceException {

        if (amount > accountBalance) {
            throw new InsufficientBalanceException(
                "Insufficient balance! Withdrawal cannot be processed."
            );
        }

        if (amount < 0) {
            throw new IllegalArgumentException(
                "Withdrawal amount cannot be negative."
            );
        }

        accountBalance -= amount;

        System.out.println("Withdrawal successful.");
        System.out.println("Withdrawn Amount: " + amount);
        System.out.println("Remaining Balance: " + accountBalance);
    }
}

public class Practicum7 {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        Account account = new Account("Rahul", 1000);

        System.out.println("Account Holder: " + account.accountHolderName);
        System.out.println("Available Balance: " + account.accountBalance);

        System.out.print("Enter withdrawal amount: ");
        double amount = sc.nextDouble();

        try {
            account.withdraw(amount);
        }
        catch (InsufficientBalanceException e) {
            System.out.println("Exception: " + e.getMessage());
        }
        catch (IllegalArgumentException e) {
            System.out.println("Error: " + e.getMessage());
        }
    }
}