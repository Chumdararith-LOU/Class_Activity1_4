import java.util.concurrent.*;

class SumTask implements Callable<Integer> {
    private int upper;
    public SumTask(int upper) { this.upper = upper; }

    public Integer call() {
        int sum = 0;
        for (int i = 1; i <= upper; i++) sum += i;
        return sum;
    }
}

public class SingleThread {
    public static void main(String[] args) {
        int upper = 100; // Example value
        ExecutorService pool = Executors.newSingleThreadExecutor();
        Future<Integer> result = pool.submit(new SumTask(upper));

        try {
            System.out.println("SingleThread sum = " + result.get());
        } catch (Exception ie) { }

        pool.shutdown();
    }
}
