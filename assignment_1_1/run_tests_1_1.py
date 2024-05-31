import subprocess
import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath


def run_executable(executable, iterations, num_of_threads):
	arguments = ['-n', str(iterations), '-p', str(num_of_threads)]

	print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Number of Points":
			num_of_points = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Estimated PI":
			estimated_PI = float(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, num_of_points, estimated_PI, execution_time

def run_tests(executables, num_of_points_list, num_of_threads_list):
	results = [['Number of Points', 'Threads',
				'Estimated PI - Serial', 'Estimated PI - Pthreads', 'Estimated PI - OpenMP',
				'Execution Time - Serial', 'Execution Time - Pthreads', 'Execution Time - OpenMP']]
	for num_of_points in num_of_points_list:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				output_serial = run_executable(executables[0], num_of_points, num_of_threads)
				threads, points, estimated_PI, exec_time = parse_output(output_serial.splitlines())
				print(exec_time, "secs")
			else:
				threads, points, estimated_PI, exec_time = ("-", "-", "-", "-")

			output_pthreads = run_executable(executables[1], num_of_points, num_of_threads)
			threads2, points2, estimated_PI2, exec_time2 = parse_output(output_pthreads.splitlines())
			print(exec_time2, "secs")

			output_omp = run_executable(executables[2], num_of_points, num_of_threads)
			threads3, points3, estimated_PI3, exec_time3 = parse_output(output_omp.splitlines())
			print(exec_time2, "secs")

			results.append([num_of_points, num_of_threads, estimated_PI, estimated_PI2, estimated_PI3, exec_time, exec_time2, exec_time3])
	
	return results
			
				
def plot_table(data, filename, display_on_screen=False):
	plt.figure(figsize=(10, 6))
	plt.axis('off')
	plt.table(cellText=data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./results").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))





executables = ['./monte_carlo_pi', './monte_carlo_pi_pthreads', './monte_carlo_pi_omp']
num_of_points_list = [10000000*(10**i) for i in range(1)]
num_of_threads_list = [1, 2, 4, 8]

results = run_tests(executables, num_of_points_list, num_of_threads_list)
plot_table(results, "./results/monte_carlo2.png")
