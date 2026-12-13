#  Inverted Search

> Find a word across many files **without opening every file.**

A **DSA project in C** built at **Emertxe Information Technologies**. It builds an *inverted index* (word → files that contain it) using a hash table and linked lists, so a search only looks at the files that actually contain the word.

![Language](https://img.shields.io/badge/language-C-blue)
![Data Structures](https://img.shields.io/badge/DSA-Hash%20Table%20%7C%20Linked%20List-green)
![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

---

## 📌 Table of Contents

- [Why Inverted Search?](#-why-inverted-search)
- [Features](#-features)
- [Data Structures Used](#-data-structures-used)
- [How It Works](#-how-it-works)
- [Getting Started](#-getting-started)
- [Menu and Sample Output](#-menu-and-sample-output)
- [database.txt Format](#-databasetxt-format)
- [Project Structure](#-project-structure)
- [Applications](#-applications)
- [Author](#-author)

---

## 💡 Why Inverted Search?

Imagine 100 files in a folder and you need to find the word **"Java"**.

| Approach | What happens | Cost |
|---|---|---|
| **Forward index** | `file → words in that file`. Open every file and scan it. | Slow, O(n²) |
| **Inverted index** | `word → files that contain it`. Look up the word, get its files instantly. | Fast |

Example with three files:

```
f1.txt → apple banana mango
f2.txt → banana orange apple
f3.txt → mango orange grapes
```

Inverted index:

```
apple  → f1, f2
banana → f1, f2
mango  → f1, f3
orange → f2, f3
grapes → f3
```

Searching `mango` means checking the index and opening **only f1 and f3**, not all the files.

> The search matches the **complete word only**: `Apple ≠ App`.

---

## ✨ Features

| # | Option | Description |
|---|---|---|
| 1 | **Create Database** | Validates the input files and builds the inverted index |
| 2 | **Display Database** | Prints every word with its file count, filenames and word counts |
| 3 | **Search Word** | Complete-word, case-insensitive search through the hash index |
| 4 | **Save Database** | Writes the database to `database.txt` |
| 5 | **Update Database** | Adds a new file to an existing database without rebuilding it |
| 6 | **Exit** | Saves the latest database to `database.txt` and quits |

---

## 🧱 Data Structures Used

- **Hash Table** with 27 slots
- **Singly Linked List** for the valid file list
- **Linked lists** for main nodes (words) and sub nodes (files)
- **File Handling**, **Structures** and **Pointers**

### Structures

```c
/* Valid file list */
typedef struct Filenode
{
    char *filename;
    struct Filenode *link;
} Filenode;

/* Main node: one per unique word */
typedef struct mainnode
{
    char word[100];
    int file_count;
    struct subnode *sublink;
    struct mainnode *mainlink;
} mainnode;

/* Sub node: one per file that contains the word */
typedef struct subnode
{
    char *filename;
    int word_count;
    struct subnode *link;
} subnode;
```

### Why 27 slots (0 to 26)?

```
a – z  →  0 – 25      index = first letter − 'a'
                      banana → 'b'(98) − 'a'(97) = 1
26     →  words starting with a non-letter (123abc, @apple)
```

### Database layout

```
Hash table                  mainlink                 sublink
[0] ──► apple (3 files) ──► ant (1 file)
              │                 │
              ▼                 ▼
        file1.txt  1        file1.txt  2
              ▼
        file2.txt  3
              ▼
        file3.txt  1
[1]  NULL
[2] ──► cat (1 file)
              ▼
        file2.txt  1
...
[26] NULL
```

---

## ⚙️ How It Works

### Phase 1: File Validation

```
./a.out file1.txt file2.txt file3.txt
```

- **No filenames** (`argc == 1`): prints an error and the expected usage.
- **Filenames given** (`argc > 1`): each file is checked for:
  1. a `.txt` extension
  2. the file exists and can be opened
  3. the file is not empty
  4. the file is not a duplicate

Valid files are added at the **last node** of a singly linked list (`insert_at_last`). Invalid files print an error and are skipped.

### Phase 2: Create and Display Database

For every word in every valid file (`insert_db`):

1. Find the hash index from the first letter.
2. Search for the main node in that slot.
   - **Word exists**: reuse the main node.
   - **New word**: create a main node.
3. Search for the filename in the sub list.
   - **File exists**: `word_count++`.
   - **New file**: create a sub node and `file_count++`.

**Display** visits all 27 slots and every main node. Empty slots are skipped.

### Phase 3: Search, Save and Update

- **Search** (`search_db`): hashes the word, goes straight to the slot and prints its files. If it is missing, it prints `Word xyz is not found in the database.`
- **Save** (`save_db`): writes every word to `database.txt`, one line per word.
- **Update** (`update_db`):
  1. Read the filename from the user
  2. Validate the `.txt` file
  3. Check if it is already in the file list
  4. If duplicate, print an error and stop
  5. If new, insert its words into the existing database (`insert_db`)
  6. Add the filename to the file list (`insert_at_last`)

> `create_db` processes **all** files in the list. `update_db` processes **only the newly added file**.

### Phase 4: Exit

Option `6` calls `save_db("database.txt")`, so the latest database (including files added through Update) is saved before the program ends.

---

## 🚀 Getting Started

### Prerequisites

- Linux (or WSL / any environment with a C compiler)
- `gcc`

### Build

```bash
git clone https://github.com/tharis04/<your-repo-name>.git
cd <your-repo-name>
gcc *.c -o a.out
```

### Run

```bash
./a.out file1.txt file2.txt file3.txt
```

### Sample input files

`file1.txt`
```
apple ant ant
```

`file2.txt`
```
cat apple apple apple
```

`file3.txt`
```
apple
```

---

## 🖥️ Menu and Sample Output

```
+------------------------------+
|     INVERTED SEARCH MENU     |
+------------------------------+
| 1. Create Database           |
| 2. Display Database          |
| 3. Search Word               |
| 4. Save Database             |
| 5. Update Database           |
| 6. Exit                      |
+------------------------------+
```

**Create Database** with `./a.out file1.txt file2.txt file3.txt file1.txt file5.txt`

```
INFO: file1.txt file, Successfully inserted!
INFO: file2.txt file, Successfully inserted!
INFO: file3.txt file, Successfully inserted!
ERROR: Duplicate file found (file1.txt)
ERROR: Unable to open file5.txt file

Database Created Successfully!!
```

**Display Database**

```
Index  Word     File Count  Filename     Count
0      apple    3           file1.txt    1
                            file2.txt    3
                            file3.txt    1
0      ant      1           file1.txt    2
2      cat      1           file2.txt    1
```

**Search Word** (`Apple`)

```
Word found in the database
Index  Word     File Count  Filename     Count
0      apple    3           file1.txt    1
                            file2.txt    3
                            file3.txt    1
```

**Update Database** (`file4.txt` contains `apple banana orange cat`)

```
Database updated with file4.txt
```

After the update: `apple` appears in 4 files, `cat` in 2 files, and `banana` and `orange` are new words.

> 📸 Add your terminal screenshots to a `screenshots/` folder and link them here:
>
> ```markdown
> ![Create Database](screenshots/create_database.jpeg)
> ![Display Database](screenshots/display_database.jpeg)
> ![Search Word](screenshots/search_word.jpeg)
> ![Save Database](screenshots/save_database.jpeg)
> ![Update Database](screenshots/update_database.jpeg)
> ```

---

## 💾 database.txt Format

```
#hash_index;word;file_count;filename;word_count
```

`filename;word_count` repeats for every file that contains the word. One line per word.

```
#0;apple;3;file1.txt;1;file2.txt;3;file3.txt;1
#0;ant;1;file1.txt;2
#2;cat;1;file2.txt;1
```

---

## 📁 Project Structure

Adjust this to match your repository.

```
Inverted_Search/
├── main.c            # menu and program flow
├── file_validation.c # argument and file validation, file list
├── create_db.c       # hash function, insert_db, create_db, display
├── search_db.c       # search
├── save_db.c         # save to database.txt
├── update_db.c       # update with a new file
├── inverted_search.h # structures and function prototypes
├── file1.txt
├── file2.txt
├── file3.txt
├── database.txt      # generated on save / exit
├── screenshots/
└── README.md
```

---

## 🌍 Applications

- **Search engines**: out of billions of web pages, only the pages containing the search word are shown.
- **Information retrieval systems**: a key data structure where an index maps content to its location, for example `"C" → websites that contain C`.

---

## 👤 Author

**Tharis Selvaraj**

- GitHub: [github.com/tharis04](https://github.com/tharis04)
- LinkedIn: [linkedin.com/in/tharis-selvaraj](https://linkedin.com/in/tharis-selvaraj)

Built as part of training at **Emertxe Information Technologies**.

---

⭐ If you found this project useful, consider giving it a star!
