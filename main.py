import turtle

from lsystem_cpp import Production, LSystemInterpreter

# ---- L-system definition (fractal plant) ----
AXIOM = "X"
PRODUCTIONS = {
    Production("X", "F+[[X]-X]-F[-FX]+X"),
    Production("F", "FF"),
}
ALPHABET = "XF+-[]"

ANGLE = 25         # degrees for + and -
STEP = 4           # length of one F
ITERATIONS = 6    # keep this modest, the string grows fast
ANIMATE = False    # True = watch the turtle walk (slow for big trees)


def generate(iterations):
    lsystem = LSystemInterpreter(AXIOM, PRODUCTIONS, ALPHABET)
    result = AXIOM
    for _ in range(iterations):
        result = lsystem()  # each call advances one iteration
    return result


def draw(commands):
    screen = turtle.Screen()
    screen.title("L-system")
    screen.bgcolor("black")
    if not ANIMATE:
        screen.tracer(0)  # draw instantly, update once at the end

    t = turtle.Turtle()
    t.hideturtle()
    t.speed(0)
    t.pensize(1)
    t.color("saddle brown")

    # start at the bottom, facing up
    t.penup()
    t.goto(0, -screen.window_height() // 2 + 30)
    t.setheading(90)
    t.pendown()

    stack = []
    amount = len(generate(ITERATIONS))
    i = 1
    for c in commands:
        print(i, "/", amount, f"({round(i/amount*100)}%)")
        i += 1

        if c == "F":
            # darker brown near the trunk, green higher in the branches
            t.color("saddle brown" if len(stack) < 2 else "forest green" if len(stack) < 4 else "lime green")
            t.forward(STEP)
        elif c == "+":
            t.right(ANGLE)
        elif c == "-":
            t.left(ANGLE)
        elif c == "[":
            stack.append((t.position(), t.heading()))
        elif c == "]":
            pos, heading = stack.pop()
            t.penup()
            t.goto(pos)
            t.setheading(heading)
            t.pendown()
        # any other symbol (like X) draws nothing

    screen.update()
    screen.mainloop()

if __name__ == "__main__":
    s = generate(ITERATIONS)
    print(f"{len(s)} symbols")
    draw(s)