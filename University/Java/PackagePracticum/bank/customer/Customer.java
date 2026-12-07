package PackagePracticum.Bank.Customer;

public class Customer {
    public int cid,cnum;
    public String cname;
    public void display(int cid,int cnum,String cname){
        System.out.println("Customer ID: "+cid);
        System.out.println("Customer Name: "+cname);
        System.out.println("Customer Number: "+cnum);
    }
}

