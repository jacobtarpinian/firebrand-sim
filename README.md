# Firebrand Simulator

A small C++ program that simulates embers (firebrands) falling through a 3D domain and records where they land. It is a learning project and a starting point for a fuller firebrand transport model.

![Ember trajectories](trajectories.png)

## What it does

- Releases user-defined number of embers from random positions with random initial velocities (fixed seed, so every run is the same)
- Moves them forward in time under gravity using semi-implicit Euler
- Marks each ember as flying, landed or out of the domain
- Saves every position at every time step to `ember.csv`

## Build and run

```bash
g++ -Wall -Wextra -o firebrand firebrand.cpp
./firebrand
python3 plot.py
```

Plotting needs Python 3 with pandas and matplotlib.

## Settings

The settings are constants at the top of `firebrand.cpp`.

| Setting | Value |
|---|---|
| Number of embers | 10 |
| Time step | 0.1 s |
| Simulated time | 60 s |
| Domain (x, y, z) | 150 × 50 × 30 m |

## Current limitations

- Gravity is the only force: no wind or drag yet
- Embers do not lose mass or burn out
- Landing positions are only accurate to within one time step of travel

## Next steps

- [ ] Find the exact point where each ember crosses the ground
- [ ] Add wind and drag
- [ ] Add mass loss and burnout
