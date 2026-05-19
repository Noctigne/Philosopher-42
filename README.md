
*This project has been created as part of the 42 curriculum by etessoer*
# 📄● Description

Philosophers is a 42 rpoject where we need to implemente the **Dining Philosophers problem**.

The goal is to simulate a group of philosophers sitting around a table. Each philosopher alternates between **eating**, **sleeping**, and **thinking**. To eat, a philosopher must pick up two forks — one on their left and one on their right. Since forks are shared resources, proper synchronization is required to prevent:

- Deadlocks  
- Data races  
- Starvation  

The simulation is built using **threads** and **mutexes** or **semaphores** for the bonus part, ensuring that shared resources are accessed safely and efficiently.

The program stops when:
- A philosopher dies (if they don't eat in time), or  
- Each philosopher has eaten a specified number of times (optional argument).

# ⚙️● Instruction

**Clone** the repository
```bash
git clone <repository_link> philosopher
```

**Compile** the program
```bash
cd philosopher
make
```

**Use** program
```
./philosopher [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] (must_eat)
```

**Arguments**

● **number of philosophers** : The number of philosophers sitting at the table (and also the number of forks).

● **time to die** : The time (in milliseconds) a philosopher can stay alive without eating.

● **time to eat** : The time (in milliseconds) a philosopher spends eating.

● **time to sleep** : The time (in milliseconds) a philosopher spends sleeping.

● **must eat** (optional) : The number of times each philosopher must eat before the simulation stops.

# 🔗● Ressources

https://rom98759.github.io/Philosophers-visualizer/ (Visualize the program execution)
