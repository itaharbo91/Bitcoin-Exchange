# Bitcoin-Exchange - Historical Price Lookup and Valuation

A C++ program that reads Bitcoin exchange rates from a CSV database and calculates portfolio values based on input transactions with robust date/value validation.

> **⭐ 100% C++98 Compliant**
> 
> CSV parsing with STL maps and error handling

## 📋 Description

**Bitcoin-Exchange** processes Bitcoin exchange rate data from a historical database and applies those rates to user input. The program validates dates and values, finds the closest historical rate for any given date, and computes Bitcoin portfolio values.

### Core Features ✅
- **CSV data loading** - Parse historical exchange rates (2009-2021)
- **Date validation** - Check format, ranges, and leap years
- **Value validation** - Range checking (0-2147483647)
- **Binary search** - Find closest historical rate (lower_bound)
- **Error handling** - Report invalid dates/values clearly
- **C++98 standard** - STL maps, queues, string parsing

## 🚀 Compilation & Usage

```bash
make                              # Compile
./btc input.txt                   # Run with input file
./btc data.csv                    # Example with historical data
```

## 🧠 How It Works

**Input Format:**
```
date | value
2011-01-02 | 3
2011-01-03 | 2.5
```

**Output:**
```
2011-01-02 => 3 * <rate> = <result>
2011-01-03 => 2.5 * <rate> = <result>
```

**Process:**
1. Load historical rates from `data.csv` (1614 entries from 2009-2021)
2. Parse user input file line by line
3. For each transaction:
   - Validate date (YYYY-MM-DD format, valid ranges)
   - Validate value (0-2147483647, no negatives)
   - Find closest rate using binary search
   - Calculate and display result

## 📚 Key Features

### Date Validation
- Format check: `YYYY-MM-DD`
- Range check: Valid year, month (1-12), day (1-31)
- Leap year handling: Feb 29 valid only on leap years
- Error report: "Error: bad input => <line>"

### Value Validation
- Range: 0 to 2,147,483,647 (INT_MAX)
- Type: Must be numeric (int or float)
- Error cases:
  - Negative: "Error: not a positive number."
  - Too large: "Error: too large a number."
  - Non-numeric: "Error: bad input => <line>"

### Rate Lookup (Binary Search)
Uses `std::map::lower_bound()` to find the closest historical rate:
- If exact date exists: use that rate
- If not: use the rate from the nearest earlier date
- If no earlier date exists: report error

## 📁 Project Structure

```
Bitcoin-Exchange/
├── Makefile                    # Build configuration
├── README.md                   # This file
├── data.csv                    # Historical rates (1614 entries)
├── input.txt                   # Example input file
│
├── includes/
│   └── BitcoinExchange.hpp    # Main class header
│
└── srcs/
    ├── main.cpp               # Entry point
    ├── BitcoinExchange.cpp    # Implementation
    └── [utility functions]
```

## 🧪 Test Cases (from input.txt)

```plaintext
2008-12-31 | 1          ❌ Error: bad input (before 2009-01-02)
2011-01-02 | 3          ✅ Valid: 3 * rate = result
2011-01-03 | abc        ❌ Error: bad input (non-numeric)
2011-01-03 | -1         ❌ Error: not a positive number
2011-01-03 | 1.2        ✅ Valid: 1.2 * rate = result
2012-01-11 | 2147483648 ❌ Error: too large a number (> INT_MAX)
2001-42-42              ❌ Error: bad input (invalid date)
2012-01-32 | 4          ❌ Error: bad input (invalid day)
2012-01-30 |            ❌ Error: bad input (empty value)
2012/01/11 | 1          ❌ Error: bad input (wrong format)
```

## 🔧 Implementation Details

### Data Storage: std::map<string, float>
```
Key: "2011-01-02", Value: 13567.89
Key: "2011-01-03", Value: 13456.78
...
```
- Keys are sorted by date (lexicographic order = chronological for YYYY-MM-DD)
- Fast lookup with O(log n) complexity

### Input Buffering: std::queue<string>
- Stores parsed lines for processing
- FIFO order matches input file order

### CSV Parsing
- Split by comma: date and value
- Trim whitespace
- Validate each component

### Binary Search: std::map::lower_bound()
```cpp
float findClosestRate(std::string const date) const
{
    std::map<std::string, float>::const_iterator it = p_data.lower_bound(date);
    
    if (it != p_data.begin())
        --it;  // Move to previous if exact date not found
    
    return it->second;
}
```

## 📊 Technical Specs

| Aspect | Details |
|--------|---------|
| **Data Size** | 1,614 historical rates (2009-2021) |
| **Date Range** | 2009-01-02 to 2021-03-07 |
| **Lookup Time** | O(log n) binary search |
| **Parse Time** | O(m log n) where m = input lines |
| **Memory** | O(1614 + input_lines) |
| **Compilation** | `-Wall -Wextra -Werror -std=c++98` |

## 🎓 Learning Points

✅ **CSV Parsing** - Read and parse structured data
✅ **STL Maps** - Sorted container with O(log n) lookup
✅ **Binary Search** - lower_bound for closest match
✅ **Input Validation** - Date/value correctness checking
✅ **Error Handling** - Clear error messages for invalid input
✅ **String Processing** - Splitting, trimming, conversion
✅ **File I/O** - Reading files line by line
✅ **Floating Point** - Exchange rate calculations

## 📝 Data Format

**data.csv (1,614 lines):**
```
date,exchange_rate
2009-01-02,0
2009-01-05,0
...
2021-03-07,53000.45
```

**input.txt (test cases):**
```
date | value
2011-01-02 | 3
...
```

## 👤 Author

[@itaharbo91](https://github.com/itaharbo91)

---

**GitHub Description**: C++ program for Bitcoin exchange rate lookup and portfolio valuation. Parses 1614 historical rates from CSV, processes transactions with strict date/value validation, calculates valuations using closest historical rates with binary search.