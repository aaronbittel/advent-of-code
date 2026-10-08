record Point(int x, int y) {

    public int manhattanDistance() {
        return Math.abs(x) + Math.abs(y);
    }
}

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

record Move(Direction direction, int length) { }

void main(String[] args) throws IOException {
    if (args.length != 1) {
        System.err.println("ERROR: invalid number of arguments");
        System.err.println("Usage: java day3.java <filepath>");
        System.exit(1);
    }

    var filepath = Path.of(args[0]);
    var lines = Files.readAllLines(filepath);

    var wire1 = parsePath(lines.get(0));
    var wire2 = parsePath(lines.get(1));

    var intersections = new HashSet<>(wire1);
    intersections.retainAll(wire2);

    var result = intersections.stream()
        .mapToInt(Point::manhattanDistance)
        .min()
        .orElseThrow();

    IO.println("part1: " + result);

    var wire1Part2 = parsePathPart2(lines.get(0));
    var wire2Part2 = parsePathPart2(lines.get(1));

    var intersectionsPart2 = new HashMap<>(wire1Part2);
    intersectionsPart2.keySet().retainAll(wire2Part2.keySet());
    for (var entry : wire2Part2.entrySet()) {
        intersectionsPart2.computeIfPresent(entry.getKey(), (_, value) -> value + entry.getValue());
    }

    var resultPart2 = intersectionsPart2.values().stream()
        .mapToInt(Integer::intValue)
        .min()
        .orElseThrow();

    IO.println("part2: " + resultPart2);
}

Set<Point> parsePath(String path) {
    var moves = Arrays.stream(path.trim().split(","))
        .map(this::parseMove)
        .toList();

    var points = new HashSet<Point>();
    var x = 0;
    var y = 0;

    for (Move move : moves) {
        for (int i = 0; i < move.length; i++) {
            switch (move.direction) {
                case UP    -> y += 1;
                case DOWN  -> y -= 1;
                case LEFT  -> x -= 1;
                case RIGHT -> x += 1;
            }
            points.add(new Point(x, y));
        }
    }

    return points;
}

Map<Point, Integer> parsePathPart2(String path) {
    var moves = Arrays.stream(path.trim().split(","))
        .map(this::parseMove)
        .toList();

    var points = new HashMap<Point, Integer>();
    var x = 0;
    var y = 0;
    var distance = 0;

    for (Move move : moves) {
        for (int i = 0; i < move.length; i++) {
            switch (move.direction) {
                case UP    -> y += 1;
                case DOWN  -> y -= 1;
                case LEFT  -> x -= 1;
                case RIGHT -> x += 1;
            }
            distance += 1;
            points.putIfAbsent(new Point(x, y), distance);
        }
    }

    return points;
}

Move parseMove(String s) {
    var direction = switch (s.charAt(0)) {
        case 'U' -> Direction.UP;
        case 'D' -> Direction.DOWN;
        case 'L' -> Direction.LEFT;
        case 'R' -> Direction.RIGHT;
        default -> throw new IllegalArgumentException("illegal direction: " + s);
    };

    return new Move(direction, Integer.parseInt(s.substring(1)));
}
