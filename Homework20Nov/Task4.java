import java.io.File;
import java.util.Scanner;

public class Task4 {

    public static long calculateDirectorySize(File dir) {
        long totalSize = 0;
        File[] files = dir.listFiles();

        if (files != null) {
            for (File file : files) {
                if (file.isFile()) {
                    totalSize += file.length();
                } else if (file.isDirectory()) {
                    totalSize += calculateDirectorySize(file);
                }
            }
        }

        printFormattedSize("Directory: " + dir.getAbsolutePath(), totalSize);
        return totalSize;
    }

    public static void printFormattedSize(String label, long bytes) {
        double kb = bytes / 1024.0;
        double mb = kb / 1024.0;
        System.out.printf("%s -> %d Bytes | %.2f KB | %.2f MB%n", label, bytes, kb, mb);
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.print("Enter directory path: ");
        String dirPath = scanner.nextLine();

        File directory = new File(dirPath);

        if (!directory.exists() || !directory.isDirectory()) {
            System.out.println("Error: The specified directory does not exist.");
        } else {
            System.out.println("\n--- Individual Directory Sizes ---");
            long grandTotalBytes = calculateDirectorySize(directory);

            System.out.println("\n--- Total Size ---");
            printFormattedSize("Total Size of '" + directory.getName() + "'", grandTotalBytes);
        }

        scanner.close();
    }
}