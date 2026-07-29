"""
Copyright 2016, University of Freiburg.
Chair of Algorithms and Data Structures.
Hannah Bast <bast@cs.uni-freiburg.de>
"""

def eval_assignment(observations, assignment):
    """ Compute the two means according to the given assignment as follows: if
    the i-th bit in the assignment is set to 0, the i-th observatio belongs to
    A, and B otherwise.

    >>> eval_assignment([1, 3, 3, 5, 6, 6, 4, 4], int("00001111", 2))
    (3.0, 5.0)
    """

    n = len(observations)
    sum1 = 0
    sum2 = 0
    num1 = 0
    num2 = 0
    for i in range(n):
        if assignment & (1 << (n - i - 1)):
            sum2 += observations[i]
            num2 += 1
        else:
            sum1 += observations[i]
            num1 += 1
    return (sum1 / num1, sum2 / num2)

if __name__ == "__main__":
    observations = [1, 3, 3, 5, 6, 6, 4, 4]
    assignment_observed = int("00001111", 2)
    means_observed = eval_assignment(observations, assignment_observed)
    delta_observed = abs(means_observed[0] - means_observed[1])
    n = len(observations)
    num_assignments = 1 << n
    count = 0
    for assignment in range(1, num_assignments - 1):
        means = eval_assignment(observations, assignment)
        delta = abs(means[0] - means[1])
        if delta >= delta_observed:
            count += 1
    print("%.1f%%" % (100 * count / (num_assignments - 2)))
