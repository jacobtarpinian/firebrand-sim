#include <iostream>
#include <random>
#include <fstream>
using namespace std;

const int n_embers = 10; // Number of embers

// Constants
const double dt = 0.1;  // Timestep
const double tmax = 60; // Simulation Time
const double g = 9.81;         // Gravity

// Mesh Domain
const double Xmin = 0, Xmax = 150;
const double Ymin = 0, Ymax = 50;
const double Zmin = 0, Zmax = 30;
// Generation Domain
double Xembmin = 5, Xembmax = 10;
double Yembmin = 5, Yembmax = 45;
double Zembmin = 10, Zembmax = 20;

// Velocity Range, Placeholder Until Velocity Field
double Speedmin = 1.0, Speedmax = 5.0;

// Ember States
enum State { Flying, Landed, BurnedOut, OutOfDomain };

// Ember Data
struct Ember {
  double x, y, z, u, v, w;
  State state;
};

// Particle Acceleration
struct Accel {
  double ax, ay, az;
};

// Random Gen
mt19937 gen(42);
// Ember Domain
uniform_real_distribution<double> Xemb(Xembmin, Xembmax),
    Yemb(Yembmin, Yembmax), Zemb(Zembmin, Zembmax), Uemb(1.0, 5.0),
    Vemb(-1.0, 1.0), Wemb(0.0, 3.0);
// Initialization function
void initialize(Ember embers[]) {
  for (int i = 0; i < n_embers; i++) {
    embers[i].x = Xemb(gen);
    embers[i].y = Yemb(gen);
    embers[i].z = Zemb(gen);
    embers[i].u = Uemb(gen);
    embers[i].v = Vemb(gen);
    embers[i].w = Wemb(gen);
    embers[i].state = Flying;
  }
}

Accel computeAccel(const Ember &e) {
  Accel a;
  a.ax = 0.0;
  a.ay = 0.0;
  a.az = -g;
  return a;
}

void checkDomain(Ember embers[]) {
  for (int i = 0; i < n_embers; i++) {
    if (embers[i].state != Flying)
      continue;

    if (embers[i].z <= Zmin) {
      embers[i].z = Zmin;
      embers[i].state = Landed;
    } else if (embers[i].x < Xmin || embers[i].x > Xmax || embers[i].y < Ymin ||
               embers[i].y > Ymax || embers[i].z > Zmax) {
      embers[i].state = OutOfDomain;
    }
  }
}

void update(Ember embers[]) {
  for (int i = 0; i < n_embers; i++) {
    if (embers[i].state != Flying)
      continue;

    Accel a = computeAccel(embers[i]);

    // Update Velocities, Semi-implicit Euler
    embers[i].u += a.ax * dt;
    embers[i].v += a.ay * dt;
    embers[i].w += a.az * dt;

    // Update Positions
    embers[i].x += embers[i].u * dt;
    embers[i].y += embers[i].v * dt;
    embers[i].z += embers[i].w * dt;
  }
}

int main() {
  ofstream file("ember.csv");
  file << "t,ember,x,y,z,state\n";

  double t = 0.0;
  int iterations = tmax/dt;
  Ember embers[n_embers];
  initialize(embers);

  for( int i=0; i< iterations; i++){
    update(embers);
    checkDomain(embers);
    t += dt;

    for (int j = 0; j < n_embers; j++) {
      file << t << "," << j << "," << embers[j].x << "," << embers[j].y
           << "," << embers[j].z << "," << embers[j].state << "\n";  }
      }
  for (const Ember &e : embers) {
    cout << e.x << " " << e.y << " " << e.z << " | " << e.state << "\n";  }

  return 0;
}
