import sys

with open('l5_newest_all', 'r') as f, open('output.txt', 'w') as out:
    for line in f:
        parts = line.strip().split(';')
        if len(parts) >= 2:
            parts[0], parts[1] = parts[1], parts[0]
        out.write(';'.join(parts) + '\n')