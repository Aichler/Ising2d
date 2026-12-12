#include "./data_work.h"

#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>


static magnetic_output_data measure_magnetization(
    spin components_for_magnetization,
    int size_of_lattice)
{
    magnetic_output_data data{};

    data.magnetization =
        static_cast<double>(components_for_magnetization.z)
        / size_of_lattice;

    data.abs_magnetization =
        std::abs(data.magnetization);

    data.sqr_magnetization =
        data.magnetization * data.magnetization;

    data.fourth_moment =
        data.sqr_magnetization * data.sqr_magnetization;

    return data;
}

void Data_work::update_output_data(
    spin const *const *const sp,
    output_data &data)
{
    spin components_for_magnetization{0};

    for (int i = 0; i < L; i++)
    {
        for (int j = 0; j < L; j++)
        {
            components_for_magnetization.z += sp[i][j].z;
        }
    }

    const magnetic_output_data mag =
        measure_magnetization(components_for_magnetization, L * L);

    data.magnetization += mag.magnetization;
    data.abs_magnetization += mag.abs_magnetization;
    data.sqr_magnetization += mag.sqr_magnetization;
    data.fourth_moment += mag.fourth_moment;
}

static void normalize_data(
    output_data &data,
    int const &count_of_steps)
{
    data.e /= count_of_steps;
    data.e2 /= count_of_steps;

    data.magnetization /= count_of_steps;
    data.abs_magnetization /= count_of_steps;
    data.sqr_magnetization /= count_of_steps;
    data.fourth_moment /= count_of_steps;
}


void Data_work::data_output(
    std::vector<output_data>* data_for_file, double &T)
{
const int observations = static_cast<int>(data_for_file->size());

for (int steps = 0; steps < observations; ++steps)
{
    normalize_data(data_for_file->at(steps), static_configuration);
}


double sum_e = 0.0;

double sum_M = 0.0;
double sum_M_abs = 0.0;
double sum_M_sqr = 0.0;

for (int steps = 0; steps < observations; ++steps)
{
    //sum_e += data.e;

    sum_M += data_for_file->at(steps).magnetization;
    sum_M_abs += data_for_file->at(steps).abs_magnetization;
    sum_M_sqr += data_for_file->at(steps).sqr_magnetization;
}


const double observ = static_cast<double>(observations);

const double e_avr = sum_e / observ;
//
const double M_avr = sum_M / observ;
const double M_abs_avr = sum_M_abs / observ;
const double M_sqr_avr = sum_M_sqr / observ;


std::stringstream file_name;
     file_name << "data/T = " << T << " L = " << L << "_st = " << static_configuration <<".dat";


std::ofstream output_file(file_name.str(), std::ios_base::trunc);
output_file << std::fixed << std::setprecision(15) << "steps" << "\t";

for (int steps = 0; steps < observations; ++steps)
{
    output_file << std::fixed << std::setprecision(15) << steps << "\t" <<
    data_for_file->at(steps).magnetization << "\t" << 
    data_for_file->at(steps).abs_magnetization << "\n";
    //data_for_file->at(steps).e;
}   


output_file.close();

}

void Data_work::close()
{
}