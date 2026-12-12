#include <iostream>
#include <math.h>
#include "spin.h"
#include "config.h"

	double get_magnetization(spin** lattice) {
		double sum = 0.0;
		for (int i = 0; i < L; i++) {
			for (int j = 0; j < L; j++) {
				sum += lattice[i][j].z;
			}
		}
		return sum / (L * L);
	}	

	double get_abs_magnetization(spin** lattice) {
			return std::abs(get_magnetization(lattice));
		}
	
	double get_sqr_magnetization(spin** lattice) {
		double m = get_magnetization(lattice);
		return m*m;
	}
