import java.net.*;
import java.io.*;

public class DateServer {
    public static void main(String[] args) {
        try {
            // Create a server socket listening on port 6013
            ServerSocket sock = new ServerSocket(6013);
            System.out.println("Server is listening on port 6013...");

            // Listen for connections continuously
            while (true) {
                Socket client = sock.accept();

                PrintWriter pout = new PrintWriter(client.getOutputStream(), true);

                // Write the Date to the socket
                pout.println(new java.util.Date().toString());

                // Close the socket and resume listening
                client.close();
            }
        } catch (IOException ioe) {
            System.err.println(ioe);
        }
    }
}
