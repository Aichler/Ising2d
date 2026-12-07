#include "./data_work.h"

#include <iostream>
#include <cmath>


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
    std::vector<output_data>* data_for_file)
{




}

void Data_work::close()
{
}