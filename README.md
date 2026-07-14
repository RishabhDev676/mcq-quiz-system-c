# 🧠 Dynamic Quiz Game in C

A dynamic console-based quiz game developed in **C** that tests users through multiple levels of increasing difficulty. The project demonstrates core C programming concepts such as **file handling, structures, pointers, modular programming, and randomization** while providing an engaging quiz experience.

---

## 🚀 Features

- 🎮 Three progressive difficulty levels
- 📂 Loads questions dynamically from an external `questions.txt` file
- 🔀 Randomizes question order every game
- 💡 Optional hint system for each question
- 📈 Automatic score calculation
- ✅ Unlock the next level by scoring **50% or higher**
- ❌ Negative marking in higher difficulty levels
- ⚠️ Dynamic warnings when close to failing a level
- 💀 Level 3 challenge: Two consecutive wrong answers end the game
- 👤 Player name input
- 🏆 Persistent high-score storage using `scores.txt`
- 🔄 Play Again option

---

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC / Turbo C++
- **IDE:** VS Code / Code::Blocks / Turbo C++
- **File Storage:** Text Files

---

## 📚 C Programming Concepts Demonstrated

- Structures (`struct`)
- File Handling (`fopen`, `fgets`, `fprintf`)
- Functions
- Arrays
- Strings
- Pointers
- Loops
- Conditional Statements
- Random Number Generation
- Modular Programming

---

## 📂 Project Structure

```
dynamic-quiz-game-c/
│
├── main.c
├── questions.txt
├── scores.txt
├── README.md
```

---

## ▶️ How to Run

### Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/dynamic-quiz-game-c.git
cd dynamic-quiz-game-c
```

### Compile

```bash
gcc main.c -o quiz
```

### Run

**Windows**

```bash
quiz.exe
```

**Linux / macOS**

```bash
./quiz
```

> Make sure `questions.txt` is present in the same directory as the executable.

---

## 🎯 Game Rules

### Level 1
- No negative marking
- Score at least **50%** to unlock the next level

### Level 2
- **-1 penalty** for every incorrect answer
- Score at least **50%** to unlock Level 3

### Level 3
- **-1 penalty** for every incorrect answer
- Two consecutive wrong answers immediately end the game

---

## 💾 High Score System

After each game:

- Player name is recorded
- Final score is saved
- Previous scores can be viewed from the High Score section

High scores are stored in:

```
scores.txt
```

---

## 📸 Screenshots

Add screenshots of:

- Welcome Screen
- Quiz Interface
- Hint System
- Level Completion
- High Scores

---

## 🎓 Learning Outcomes

This project helped me strengthen my understanding of:

- Problem Solving
- Modular Programming
- File Handling
- Data Structures using `struct`
- Pointer Usage
- Game Logic Design
- Console Application Development

---

## 🔮 Future Improvements

- Timer-based questions
- Random question categories
- Difficulty selection
- Leaderboard sorting
- Colorful console interface
- Better input validation
- Question editor for admins

---

## 👨‍💻 Author

**Rishabh Dev**

If you found this project interesting, consider giving it a ⭐ on GitHub!
