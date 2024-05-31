import subprocess
import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath


def run_executable(executable, iterations, num_of_threads):
	arguments = ['-i', str(iterations), '-p', str(num_of_threads)]

	print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Number of iterations":
			num_of_iterations = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Sum using mutexes" or splits[0] == "Sum using fatomic":
			total_sum = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, num_of_iterations, total_sum, execution_time

def run_tests(executables, iterations_list, num_of_threads_list):
	results = [['Iterations', 'Threads', 'Execution Time using Mutexes', 'Execution Time using fatomic']]
	for iterations in iterations_list:
		for num_of_threads in num_of_threads_list:
			output_mutex = run_executable(executables[0], iterations, num_of_threads)
			threads, num_of_iters, sum, exec_time = parse_output(output_mutex.splitlines())
			print(exec_time, "secs")

			output_fatomic = run_executable(executables[1], iterations, num_of_threads)
			threads2, num_of_iters2, sum2, exec_time2 = parse_output(output_fatomic.splitlines())
			print(exec_time2, "secs")

			results.append([num_of_iters, threads, exec_time, exec_time2])
	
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





executables = ['./sum_mutex', './sum_fatomic']
iterations_list = [100000*(10**i) for i in range(6)] 
num_of_threads_list = [1, 2, 4, 8]

# iterations_list = [1000] 
# num_of_threads_list = [1, 2]


results = run_tests(executables, iterations_list, num_of_threads_list)
plot_table(results, "./results/calculate_sum.png")
