public class Task3 {
    public static int sumOfDigits(int x) {
        if (x == 0) {
            return 0;
        }
        return (x % 10) + sumOfDigits(x / 10);
    }

    public static void main(String[] args) {
        int number = 1342;
        System.out.println("Sum of digits of " + number + ": " + sumOfDigits(number));
    }
}