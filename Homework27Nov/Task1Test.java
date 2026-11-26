public class Task1Test {
    public static void main(String[] args) {
        Point p1 = new Point(5, 3);
        System.out.println("Initial p1: " + p1);
        System.out.println("Distance from origin: " + p1.distanceFromOrigin());

        p1.translate(2, 1);
        System.out.println("After translate(2, 1): " + p1);

        p1.setLocation(1, 2);
        System.out.println("After setLocation(1, 2): " + p1);

        Point p2 = new Point(4, 6);
        System.out.println("Point p2: " + p2);
        System.out.println("Distance between p1 and p2: " + p1.distance(p2));
    }
}