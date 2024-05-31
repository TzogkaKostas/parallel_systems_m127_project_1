import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.plot_functions import plot_table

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
				'Execution Time - Serial', 
				'Execution Time - Pthreads', 'Speedup - Pthreads', 'Efficiency - Pthreads',
				'Execution Time - OpenMP', 'Speedup - OpenMP', 'Efficiency - OpenMP']]
	for num_of_points in num_of_points_list:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				output_serial = run_executable(executables[0], num_of_points, num_of_threads)
				threads, points, estimated_PI, exec_time = parse_output(output_serial.splitlines())
				print(exec_time, "secs")

			output_pthreads = run_executable(executables[1], num_of_points, num_of_threads)
			threads2, points2, estimated_PI2, exec_time2 = parse_output(output_pthreads.splitlines())
			print(exec_time2, "secs")
			speedup2 = exec_time/exec_time2
			efficiency2 = speedup2/num_of_threads

			output_omp = run_executable(executables[2], num_of_points, num_of_threads)
			threads3, points3, estimated_PI3, exec_time3 = parse_output(output_omp.splitlines())
			print(exec_time2, "secs")
			speedup3 = exec_time/exec_time3
			efficiency3 = speedup3/num_of_threads


			results.append([num_of_points, num_of_threads,
				   			str(exec_time),
				   			str(exec_time2), str(speedup2), str(efficiency2),
				   			str(exec_time3), str(speedup3), str(efficiency3)])
	
	return results




executables = ['./monte_carlo_pi', './monte_carlo_pi_pthreads', './monte_carlo_pi_omp']
num_of_points_list = [10000000*(10**i) for i in range(3)]
num_of_threads_list = [1, 2, 4, 8]

# results = run_tests(executables, num_of_points_list, num_of_threads_list)
results = [['Number of Points', 'Threads', 'Execution Time - Serial', 'Execution Time - Pthreads', 'Speedup - Pthreads', 'Speedup - Pthreads', 'Execution Time - OpenMP', 'Speedup - OpenMP', 'Efficiency - OpenMP'], [10000000, 1, '0.399382', '0.378018', '1.0565158272886477', '1.0565158272886477', '0.417046', '0.9576449600283903', '0.9576449600283903'], [10000000, 2, '0.399382', '0.207356', '1.9260691757171242', '0.9630345878585621', '0.215981', '1.84915339775258', '0.92457669887629'], [10000000, 4, '0.399382', '0.117368', '3.4028184854474817', '0.8507046213618704', '0.109761', '3.6386512513552174', '0.9096628128388043'], [10000000, 8, '0.399382', '0.065902', '6.0602409638554215', '0.7575301204819277', '0.068788', '5.80598360179101', '0.7257479502238763'], [100000000, 1, '3.90044', '3.843935', '1.014699780303257', '1.014699780303257', '3.884966', '1.0039830464410757', '1.0039830464410757'], [100000000, 2, '3.90044', '1.958313', '1.99173472269244', '0.99586736134622', '1.988434', '1.961563723010168', '0.980781861505084'], [100000000, 4, '3.90044', '1.043404', '3.738187701024723', '0.9345469252561808', '1.060612', '3.6775371200778415', '0.9193842800194604'], [100000000, 8, '3.90044', '0.625169', '6.239016969811363', '0.7798771212264204', '0.614033', '6.352166740224059', '0.7940208425280074'], [1000000000, 1, '39.053775', '38.649371', '1.010463404436776', '1.010463404436776', '38.010475', '1.027447696983529', '1.027447696983529'], [1000000000, 2, '39.053775', '19.51036', '2.0016942280921524', '1.0008471140460762', '20.239567', '1.929575617897359', '0.9647878089486795'], [1000000000, 4, '39.053775', '10.660939', '3.6632584615670343', '0.9158146153917586', '10.829675', '3.6061816259490707', '0.9015454064872677'], [1000000000, 8, '39.053775', '6.330067', '6.169567399523576', '0.771195924940447', '6.343824', '6.156188286434176', '0.769523535804272']]
print(results)
plot_table(results, "./results/monte_carlo.png", (10, 6))
