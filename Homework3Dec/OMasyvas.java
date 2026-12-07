public class OMasyvas<T> {
    private T[] array;

    @SuppressWarnings("unchecked")
    public OMasyvas(int size) {
        if (size < 0) {
            throw new IllegalArgumentException("Size cannot be negative");
        }
        this.array = (T[]) new Object[size];
    }

    public void set(int index, T value) throws Exception {
        if (index < 0 || index >= array.length) {
            throw new Exception("Index out of bounds: " + index);
        }
        array[index] = value;
    }

    public T get(int index) throws Exception {
        if (index < 0 || index >= array.length) {
            throw new Exception("Index out of bounds: " + index);
        }
        return array[index];
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < array.length; i++) {
            sb.append(i).append("=>");
            if (array[i] instanceof String) {
                sb.append("\"").append(array[i]).append("\"");
            } else {
                sb.append(array[i]);
            }
            if (i < array.length - 1) {
                sb.append(", ");
            }
        }
        sb.append("]");
        return sb.toString();
    }

    public static void main(String[] args) {
        try {
            OMasyvas<String> list = new OMasyvas<>(3);
            list.set(0, "value1");
            list.set(1, "value2");
            list.set(2, "value3");

            System.out.println(list.toString());
            System.out.println("Element at index 1: " + list.get(1));

            list.get(5);
        } catch (Exception e) {
            System.out.println("Caught Exception: " + e.getMessage());
        }
    }
}