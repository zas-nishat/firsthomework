public class Task2Test {
    public static void main(String[] args) {
        Line defaultLine = new Line();
        System.out.println("Default line: " + defaultLine);

        Point start = new Point(1, 2);
        Point end = new Point(4, 6);
        Line line1 = new Line(start, end);
        System.out.println("Parameterized line: " + line1);
        System.out.println("Length of line1: " + line1.length());

        line1.setP2(new Point(1, 10));
        System.out.println("Updated line1: " + line1);
        System.out.println("New length of line1: " + line1.length());
    }
}