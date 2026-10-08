import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;

void main(String []args) throws IOException {
    if (args.length != 1) {
        System.err.println("ERROR: invalid argument count");
        System.err.println("Usage: java day2.java <filepath>");
        System.exit(1);
    }

    var filepath = Path.of(args[0]);
    var program = parse(filepath);

    IO.println("part1: " + part1(program));
    IO.println("part2: " + part2(program));
}

int part1(int[] program) {
    return runProgram(program.clone(), 12, 2);
}

int part2(int[] program) {
    for (int noun = 0; noun < 100; noun++) {
        for (int verb = 0; verb < 100; verb++) {
            if (runProgram(program.clone(), noun, verb) == 19690720) {
                return 100 * noun + verb;
            }
        }
    }

    throw new IllegalStateException("no solution found");
}

int runProgram(int[] program, int noun, int verb) {
    program[1] = noun;
    program[2] = verb;

    var index = 0;
    while (true) {
        var cmd = program[index];
        switch (cmd) {
            case 1 -> {
                var op1 = program[program[index+1]];
                var op2 = program[program[index+2]];
                program[program[index+3]] = op1 + op2;
                index += 4;
            }
            case 2 -> {
                var op1 = program[program[index+1]];
                var op2 = program[program[index+2]];
                program[program[index+3]] = op1 * op2;
                index += 4;
            }
            case 99 -> {
                return program[0];
            }
            default -> throw new IllegalStateException(String.format("illegal command: %d", cmd));
        }
    }
}

int[] parse(Path filepath) throws IOException {
    return Arrays.stream(Files.readString(filepath).trim().split(","))
    .mapToInt(Integer::parseInt)
    .toArray();
}

void debugProgram(int[] program) {
    IO.println(Arrays.toString(program));
}
