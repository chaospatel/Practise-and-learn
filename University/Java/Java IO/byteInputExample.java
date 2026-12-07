
import java.io.*;

public class byteInputExample {
    public static void main(String[] args) {
        FileInputStream file = new  FileInputStream("input.txt");
        int data;
        while ((data=file.read())!=-1){
            System.out.println((char)data);
        }
        file.close();
    }
}
