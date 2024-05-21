#!/bin/bash

function run_test() {
	executable_name=$1
	echo -e "########################################### Executable: $executable_name ###########################################"
	local number_of_threads=("${!2}")
	local number_of_points=("${!3}")

	for p in "${number_of_threads[@]}"
	do
		for n in "${number_of_points[@]}"
		do
			./$executable_name -p $p -n $n
			echo -e ""
		done
	done
}

number_of_threads=(1)
number_of_points=(1000 10000 100000 1000000)
run_test "monte_carlo_pi" number_of_threads[@] number_of_points[@]


number_of_threads=(1 2 4 6)
number_of_points=(1000 10000 100000 1000000)
run_test "monte_carlo_pi_pthreads" number_of_threads[@] number_of_points[@]


number_of_threads=(1 2 4 6)
number_of_points=(1000 10000 100000 1000000)
run_test "monte_carlo_pi_omp" number_of_threads[@] number_of_points[@]




