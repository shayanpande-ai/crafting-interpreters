package com.craftinginterpreters.lox;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.file.Files;
import java.nio.file.Path;

public class Lox {

    public static void main(String[] args)
            throws IOException {

        if (args.length > 1) {
            System.err.println("Usage: jlox [script]");
            System.exit(64);
        } else if (args.length == 1) {
            runFile(args[0]);
        } else {
            runPrompt();
        }
    }

    private static void runFile(String path)
            throws IOException {

        String source = Files.readString(Path.of(path));

        run(source);
    }

    private static void runPrompt()
            throws IOException {

        BufferedReader reader = new BufferedReader(
                new InputStreamReader(System.in));

        while (true) {
            System.out.print("> ");

            String line = reader.readLine();

            if (line == null)
                break;

            run(line);
        }
    }

    private static void run(String source) {
        System.out.println("Received: " + source);
    }
}