import java.io.File;
import java.io.FileNotFoundException;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Scanner;

public class TemperatureAnalysis {
    public static void main(String[] args) {
        List<Double> temperatures = new ArrayList<>();
        File file = new File("temperatures.txt");

        try (Scanner scanner = new Scanner(file)) {
            while (scanner.hasNext()) {
                if (scanner.hasNextDouble()) {
                    temperatures.add(scanner.nextDouble());
                } else {
                    scanner.next();
                }
            }
        } catch (FileNotFoundException e) {
            System.out.println("Error: temperatures.txt file not found.");
            return;
        }

        if (temperatures.isEmpty()) {
            System.out.println("No temperature data found in the file.");
            return;
        }

        double maxTemp = Collections.max(temperatures);
        double minTemp = Collections.min(temperatures);

        double sum = 0;
        for (Double temp : temperatures) {
            sum += temp;
        }
        double averageTemp = sum / temperatures.size();

        System.out.println("Temperatures read: " + temperatures);
        System.out.println("Maximum Temperature: " + maxTemp);
        System.out.println("Minimum Temperature: " + minTemp);
        System.out.printf("Average Temperature: %.2f%n", averageTemp);
    }
}