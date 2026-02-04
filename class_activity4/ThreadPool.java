import java.util.concurrent.*;

class WorkerTask implements Runnable {
    public void run() {
        System.out.println(Thread.currentThread().getName() + " is executing a task.");
    }
}

public class ThreadPool {
    public static void main(String[] args) {
        int numTasks = 5;
        ExecutorService pool = Executors.newCachedThreadPool();

        for (int i = 0; i < numTasks; i++)
            pool.execute(new WorkerTask());

        pool.shutdown();
    }
}
