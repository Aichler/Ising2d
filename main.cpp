#include <iostream>
#include <iomanip>
#include <math.h>
#include <vector>
#include <random>
#include <string>
#include <ctime>
#include "config.h"
#include "spin.h"
#include "data_work.h"      
#include "data_step.h"
#include <filesystem>
#include <unordered_set>
#include "mt19937-64.c"


std::mt19937_64 generator{std::random_device{}()};
std::uniform_int_distribution<int> spin_rand(0, 1);
std::uniform_int_distribution<int> site_rand(0, L - 1);

double get_random_i_or_j(double min_value, double max_value)
{
    return genrand64_real2()*(max_value-min_value) + min_value;
}

inline int get_random_spin()
{
    return spin_rand(generator) == 0 ? 1 : -1;
}


double get_energy_two_spin(const spin& sp_1, const spin& sp_2)
{
    return (-J*(sp_1.z * sp_2.z));
}

double get_energy_neighbors(spin const *const *const sp, int const& i, int const& j) noexcept
{
	double energy = 0;
	energy += get_energy_two_spin(sp[i][j], sp[(i - 1 + L) % L][j]);
	energy += get_energy_two_spin(sp[i][j], sp[(i + 1) % L][j]);
	energy += get_energy_two_spin(sp[i][j], sp[i][(j - 1 + L) % L]);
	energy += get_energy_two_spin(sp[i][j], sp[i][(j + 1) % L]);
	return energy;
}

double get_total_energy(spin** lattice) {
	double total_energy = 0;
	for (int i = 0; i < L; i++){
		for (int j = 0; j < L; j++){
		 total_energy += get_energy_neighbors(lattice, i, j);
		}
	}
	return total_energy / 2.0; 
}

void algoritm_Metropolis(double T)
{
	std::vector<output_data> data_for_file(maxMCS);

	for (int step = 0; step < static_configuration; ++step)
	{

    spin** lattice = new spin*[L];
    for (int i = 0; i < L; ++i) {
        lattice[i] = new spin[L];
    }

double m0 = 0.0;

for (int i = 0; i < L; ++i)
{
    for (int j = 0; j < L; ++j)
    {
        m0 += lattice[i][j].z;
    }
}

m0 /= static_cast<double>(L * L);
std::cout << "Initial magnetization = " << m0 << '\n';
		//std::string filename = folder + "/energy_step_" + std::to_string(step) +".txt";
		//Data_work::init(filename);



		for(int mcs = 0; mcs < maxMCS; mcs++){
			for (int n = 0; n < L * L; n++){
				int i = site_rand(generator);
				int j = site_rand(generator);
			
				spin selected_spin = lattice[i][j];
				double E1 = get_energy_neighbors(lattice, i, j);

				lattice[i][j].z = get_random_spin();
				double E2 = get_energy_neighbors(lattice, i, j);
				
				double dE = E2 - E1;
				const long double rand_value = get_random_i_or_j(0,1);
				
				if (dE > 0 && rand_value >= exp(-dE / T)) {
					lattice[i][j] = selected_spin;
				}
			}	
            

				Data_work::update_output_data(lattice, data_for_file[mcs]);

		} 		
		Data_work::close();


		for (int i = 0; i < L; ++i) {
        delete[] lattice[i];
    }
    delete[] lattice;



	}

	Data_work::data_output(&data_for_file, T);
}

int main()
{
    std::cout << "Starting simulation..." << std::endl;

    for (double t_int = T_start; t_int <= T_end; t_int+=dT) {

        //double T_current = t_int / 10.0;
        std::cout << "Temperature: " << t_int << std::endl;
        algoritm_Metropolis(t_int);
    }
  
	return 0;
}
