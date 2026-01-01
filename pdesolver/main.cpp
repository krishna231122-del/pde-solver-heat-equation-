#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>

int main() {
    // Parameters
    int Nx = 50;          // Number of spatial points
    double L = 1.0;       // Length of rod
    double dx = L / (Nx - 1);
    double dt = 0.0005;   // Time step
    double alpha = 0.01;  // Thermal diffusivity
    int steps = 500;      // Time steps

    // Stability condition
    double r = alpha * dt / (dx * dx);
    if (r > 0.5) {
        std::cout << "Warning: Scheme may be unstable!" << std::endl;
    }

    // Temperature array
    std::vector<double> u(Nx, 0.0);
    std::vector<double> u_new(Nx, 0.0);

    // Initial condition: hot in center
    for (int i = 0; i < Nx; i++) {
        double x = i * dx;
        u[i] = exp(-50 * pow(x - 0.5, 2));
    }

    // Time stepping
    for (int t = 0; t < steps; t++) {
        for (int i = 1; i < Nx - 1; i++) {
            u_new[i] = u[i] + r * (u[i + 1] - 2 * u[i] + u[i - 1]);
        }

        // Boundary conditions
        u_new[0] = 0.0;
        u_new[Nx - 1] = 0.0;

        u = u_new;
    }

    // Save result
    std::ofstream file("output.txt");
    for (int i = 0; i < Nx; i++) {
        file << i * dx << " " << u[i] << "\n";
    }
    file.close();

    std::cout << "Simulation complete. Output saved to output.txt\n";
    return 0;
}
