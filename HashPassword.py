import hashlib
def hashtest(user_input):
    # Encode and hash the input
    hashed_value = hashlib.sha256(user_input.encode()).hexdigest()
    # Output the hash - this slows down the process KRR commented out to improve performance
    # print("SHA-256 hash:", hashed_value)
    return hashed_value