from HashPassword import hashtest
import string
import time # needed to run a timer
def generate_combinations(length, chars=string.ascii_lowercase):
    from itertools import product
    return [''.join(p) for p in product(chars, repeat=length)]

# Defining brute force password variable and potential combinations
def brute_force(target_hash, length=4):
    counter = 0
    chars = string.ascii_lowercase + string.ascii_uppercase + string.digits
    combinations = generate_combinations(length, chars)

    # Begin Cracking the Password
    for combination in combinations:
        # Hash the current combination
        hashed_combination = hashtest(combination)

        # How any looked at
        counter += 1

        # Compare the hashed combination with the target hash
        if hashed_combination == target_hash:
            print("Password found:", combination)
            print("Looked at ", counter) #added to see how many we looked at
            return combination

        # If none of the combinations match - not found
    print("Password not found.")
    return None

def main():
    # User enters their 4 character password
    user_text = input("Enter text to hash: ")
    # Start the timer
    start_time = time.time()
    target_hash = hashtest(user_text)
    # Call the brute force function
    brute_force(target_hash)
    # Stop the timer
    end_time = time.time()
    # Calculate the elapsed time
    elapsed_time = end_time - start_time
    # Show the time results in seconds KRR
    print(f"Execution time: {elapsed_time:.4f} seconds")
    print("Target hash:", target_hash)



if __name__ == "__main__":
    main()
