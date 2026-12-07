class Main {
 static void func(int i, int j) {
 if (i < j) {
 int x = 0;
 while (x < 10) { j += 2;
 x++;
 }
 }
 System.out.print(i);
 }
 public static void main(String[] args) {
 int i = 9, j = 10;
 func(i, j);
 }
}