import os

def load_books(filename):
    books = []
    if not os.path.exists(filename):
        print(f"Error: '{filename}' does not exist.")
        return books

    with open(filename, 'r') as file:
        for line in file:
            parts = line.strip().split(',')
            if len(parts) == 3:
                try:
                    year = int(parts[2])
                    books.append((parts[0], parts[1], year))
                except ValueError:
                    print(f"Invalid year found for book: {parts}")
    return books

def analyze_years(books):
    years = [book[2] for book in books]
    if not years:
        print("No books to analyze.")
        return

    oldest = min(years)
    newest = max(years)
    average = sum(years) / len(years)
    
    print(f"Oldest publishing year: {oldest}")
    print(f"Newest publishing year: {newest}")
    print(f"Average publishing year: {average:.0f}")

if __name__ == "__main__":
    filename = "books.txt"
    books = load_books(filename)
    analyze_years(books)
