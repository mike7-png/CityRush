# 2D Adventure Game (C++)

## Description
This is a simple 2D game developed in **C++** using [SGG Library](https://github.com/cgaueb/sgg) of AUEB, where the player chooses a character at the start and must travel through **three cities** to win.

Available characters:
- **Golem**
- **Man**
- **Robot**

Your main objective is to collect a total of **€1000** across all cities and successfully pass through portals to progress.

---

## Gameplay Mechanics

- You start with **3 lives**.
- Each city contains **€100 bills** that must be collected.
- To enter the portal and move to the next city, you must collect **all €100 bills** in the current city.
- If you try to enter the portal without collecting all the money, you **die**.
- Enemies:
  - **Dragons**
  - **Ninjas**
- If a dragon or a ninja hits you, you lose **1 life**.
- You lose **1 life** from fall damage landing to the ground. There is no fall damage landing to the boxes.
- If you eat **3 times**, you gain **+1 extra life**.
- You win after crossing all three cities and collecting **€1000** in total.

---

## Controls
- **W**: Move Up  
- **A**: Move Left  
- **D**: Move Right  

---

## File Structure
The executable code is located on **CityRush/stage1**.        
The rest folders contain different utilities from the library and assets used for the implementation of the UI of the game.

---

## In-Game Screenshots

### Main Menu & Character Selection
![Main Menu](https://github.com/user-attachments/assets/9a159f13-70d8-4461-8071-646e4690a2a1) ![Character Selection](https://github.com/user-attachments/assets/2b43aaed-50fd-4f39-a416-dd850a53a26b)

---

### The Three Cities
![Paris](https://github.com/user-attachments/assets/be132ada-cdaf-4af0-8a47-9a0eb12fcac2) ![London](https://github.com/user-attachments/assets/cef003fd-ebde-45f7-a9e2-224c5d710dab) ![New York](https://github.com/user-attachments/assets/24e2cd7f-6ebd-4aad-b293-29316e44d5ab)

