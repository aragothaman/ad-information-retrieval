// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Hannah Bast <bast@cs.uni-freiburg.de>.

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.net.ServerSocket;
import java.net.Socket;
import java.text.SimpleDateFormat;
import java.util.Date;

/**
 * Demo search server
 *
 * IMPORTANT: For the exercise sheet, please adhere to the following:
 *
 *  1.  The main program should be called SearchServerMain
 *  2.  It should take exactly TWO arguments: <file> <port>, where
 *      <file> is the full path to the file with the movie records,
 *      and <port> is the port on which the server is listening.
 *
 */
public class SearchServerMain {

  public static void main(String[] args) throws IOException {

    // Parse the command line arguments.
    if (args.length != 2) {
      System.out.println("Usage: java SearchDemoServerMain <file> <port>");
      System.exit(1);
    }
    String inputFile = args[0];
    int port = Integer.parseInt(args[1]);

    ServerSocket server = new ServerSocket(port);
    BufferedWriter out = null;

    while (true) {
      System.out.print("\033[1;34mWaiting for query on port "
          + port +  " .... \033[0m");
      Socket client = server.accept();
      Date now = new Date();
      SimpleDateFormat df = new SimpleDateFormat("dd-MMM-yyyy hh:mm:ss");
      System.out.println("received request on " + df.format(now));

      BufferedReader requestReader = new BufferedReader(
          new InputStreamReader(client.getInputStream()));
      String requestString = requestReader.readLine();
      System.out.println("Request string is " + requestString);

      BufferedWriter responseWriter  = new BufferedWriter(
          new OutputStreamWriter(client.getOutputStream()));
      responseWriter.write("Go away!\n");
      responseWriter.flush();
      responseWriter.close();
      requestReader.close();
      client.close();
    }
  }
}
