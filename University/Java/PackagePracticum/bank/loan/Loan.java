package Bank.Loan;

public class Loan {

    public String ltype;
    public int lnum, lamount;

    public void display() {
        System.out.println("Loan Information");
        System.out.println("Loan Number: " + lnum);
        System.out.println("Loan Type: " + ltype);
        System.out.println("Loan Amount: " + lamount);
    }
}
