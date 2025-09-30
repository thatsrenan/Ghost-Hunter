# Ghost Hunter 👻
![C](https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c&logoColor=white)  
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-lightgrey?style=for-the-badge&logo=linux&logoColor=white&logo=windows)  
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)  
![Status](https://img.shields.io/badge/Status-Stable-brightgreen?style=for-the-badge)

A terminal-based game written in **C**, where your goal is to get pills, use them to bomb the ghosts and win.  
I created this game to test my knowledge, and pratice Code Modulazation, Data Strucure, Control Flow, Function, Encapsulation and Procedural Programming.

## 🙋‍♂️ Help Me
I'm still learning, so if you think that there's something I can improve in my code, feel free to contribute!  
Fork the repository, create a new branch, and submit a pull request.

## 🗂️ Structure
├── main.c # Main file; Where the game runs  
├── game_logic.c # Main game functionalities; The logic  
├── game_logic.h  
├── map.c # Map manipulation  
├── map.h  
├── map.txt # Map  
├── score.c # Score control  
├── score.h  
├── ui.c # Terminal control; User interface  
├── ui.h  

## ⚙️ Installation & Execution

### 🔧 Compile
**On Linux/macOS:**
```bash
gcc main.c game_logic.c map.c score.c ui.c -o ghost_hunter
```
**On Windows (via MinGW):**
```bash
gcc main.c game_logic.c map.c score.c ui.c -o ghost_hunter.exe
```
### ▶️ Run
```bash
./ghost_hunter
```

## 📜 License
This project is open-source and released under the MIT License.  
You are free to use, modify, and distribute the code, as long as the original copyright notice is included.  
For the full license text, see the [LICENSE](LICENSE) file.

## 👨‍💻 Developed by Renan Castro
It is originally a project of the C Formation from Alura, but the improvements (score, ui, main, menu, tutorial, and more) were all developed by me.

## 🚀 Future
I'm willing to improve this game. Once I improve something, with your help, I'll update this section.
- [ ] Better encapsulating
- [ ] Better ghost movement logic
- [ ] More levels
- [ ] Difficulties
- [ ] Maybe better visuals

## 🙏 THX for Reading
