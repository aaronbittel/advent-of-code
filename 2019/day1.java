import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.function.IntUnaryOperator;

void main(String []args) throws IOException {
    if (args.length != 1) {
        System.err.println("ERROR: wrong number of arguments");
        System.err.println("Usage: java day1.java <filepath>");
        System.exit(1);
    }

    var filepath = Path.of(args[0]);

    IO.println("part 1: " + part1(filepath));
    IO.println("part 2: " + part2(filepath));
}

int part1(Path filepath) throws IOException {
    return sumFuel(filepath, this::getFuel);
}

int part2(Path filepath) throws IOException {
    return sumFuel(filepath, this::getTotalFuel);
}

int sumFuel(Path filepath, IntUnaryOperator calculator) throws IOException {
    try (var lines = Files.lines(filepath)) {
        return lines
            .mapToInt(Integer::parseInt)
            .map(calculator)
            .sum();
    }
}

int getTotalFuel(int mass) {
    var total = 0;
    while ((mass = getFuel(mass)) > 0) {
        total += mass;
    }
    return total;
}

int getFuel(int mass) {
    return (mass / 3) - 2;
}
