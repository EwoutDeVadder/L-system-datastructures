from lsystem_cpp import Production, LSystemInterpreter

productions = {Production("A", "AB"), Production("B", "A")}
lsystem = LSystemInterpreter("ABA", productions, "AB")

for i in range(1, 6):
    print(i, lsystem())          # 1 ABAAB, 2 ABAABABA, ...

lsystem.reset()
print("after reset:", lsystem())

# error handling: C++ exceptions arrive as ValueError
try:
    LSystemInterpreter("ABX", productions, "AB")
except ValueError as e:
    print("ValueError:", e)