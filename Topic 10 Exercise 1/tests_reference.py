# REFERENCE tests (given to students)

PROGRAM_ARGS = [
    ["open", "anna", "100", "open", "ben", "500", "deposit", "anna", "50", "withdraw", "ben", "120", "balance", "anna", "balance", "ben", "ranking"],  # Basics: open, deposit, withdraw, balance, ranking
    ["open", "s", "80", "withdraw", "s", "81", "withdraw", "s", "80", "withdraw", "s", "1", "balance", "s", "deposit", "s", "10", "balance", "s"],  # Withdraw limit: balance may reach exactly 0 but never go below
    ["open", "a", "100", "open", "b", "200", "transfer", "b", "a", "150", "transfer", "b", "a", "100", "balance", "a", "balance", "b", "transfer", "a", "b", "250", "transfer", "a", "b", "1", "balance", "a", "balance", "b"],  # Transfer: success, insufficient funds, nothing changes on failure
    ["open", "a", "10", "open", "b", "10", "transfer", "x", "y", "5", "transfer", "a", "y", "5", "transfer", "x", "b", "5", "transfer", "a", "b", "0", "transfer", "a", "b", "-5", "transfer", "a", "b", "20", "transfer", "a", "b", "5", "balance", "a", "balance", "b"],  # Transfer errors: order of the checks, bad amount, insufficient funds
    ["open", "x", "-5", "open", "x", "0", "open", "x", "-5", "open", "x", "5", "balance", "x", "open", "y", "5", "ranking"],  # Open: negative initial balance is checked before duplicate id, 0 is allowed
    ["open", "x", "10", "deposit", "x", "0", "deposit", "x", "-5", "deposit", "nobody", "10", "deposit", "nobody", "-5", "withdraw", "x", "0", "withdraw", "x", "-5", "withdraw", "nobody", "10", "withdraw", "nobody", "-5", "balance", "nobody", "balance", "x"],  # Bad amounts and unknown accounts in deposit/withdraw/balance
    ["ranking", "open", "m", "100", "open", "d", "100", "open", "z", "300", "open", "a", "100", "open", "k", "50", "ranking"],  # Ranking: empty bank, richest first, equal balances ordered by id
    [],  # No arguments: the demo
]

EXPECTED_OUTPUTS = [
    # Basics: open, deposit, withdraw, balance, ranking
    (
        "open anna 100 -> ok\n"
        "open ben 500 -> ok\n"
        "deposit anna 50 -> ok\n"
        "withdraw ben 120 -> ok\n"
        "balance anna -> 150\n"
        "balance ben -> 380\n"
        "ranking ->\n"
        "  1. ben 380\n"
        "  2. anna 150\n"
    ),
    # Withdraw limit: balance may reach exactly 0 but never go below
    (
        "open s 80 -> ok\n"
        "withdraw s 81 -> [runtime] insufficient funds in 's'\n"
        "withdraw s 80 -> ok\n"
        "withdraw s 1 -> [runtime] insufficient funds in 's'\n"
        "balance s -> 0\n"
        "deposit s 10 -> ok\n"
        "balance s -> 10\n"
    ),
    # Transfer: success, insufficient funds, nothing changes on failure
    (
        "open a 100 -> ok\n"
        "open b 200 -> ok\n"
        "transfer b a 150 -> ok\n"
        "transfer b a 100 -> [runtime] insufficient funds in 'b'\n"
        "balance a -> 250\n"
        "balance b -> 50\n"
        "transfer a b 250 -> ok\n"
        "transfer a b 1 -> [runtime] insufficient funds in 'a'\n"
        "balance a -> 0\n"
        "balance b -> 300\n"
    ),
    # Transfer errors: order of the checks, bad amount, insufficient funds
    (
        "open a 10 -> ok\n"
        "open b 10 -> ok\n"
        "transfer x y 5 -> [runtime] no such account 'x'\n"
        "transfer a y 5 -> [runtime] no such account 'y'\n"
        "transfer x b 5 -> [runtime] no such account 'x'\n"
        "transfer a b 0 -> [argument] amount must be positive\n"
        "transfer a b -5 -> [argument] amount must be positive\n"
        "transfer a b 20 -> [runtime] insufficient funds in 'a'\n"
        "transfer a b 5 -> ok\n"
        "balance a -> 5\n"
        "balance b -> 15\n"
    ),
    # Open: negative initial balance is checked before duplicate id, 0 is allowed
    (
        "open x -5 -> [argument] initial balance cannot be negative\n"
        "open x 0 -> ok\n"
        "open x -5 -> [argument] initial balance cannot be negative\n"
        "open x 5 -> [runtime] account 'x' already exists\n"
        "balance x -> 0\n"
        "open y 5 -> ok\n"
        "ranking ->\n"
        "  1. y 5\n"
        "  2. x 0\n"
    ),
    # Bad amounts and unknown accounts in deposit/withdraw/balance
    (
        "open x 10 -> ok\n"
        "deposit x 0 -> [argument] amount must be positive\n"
        "deposit x -5 -> [argument] amount must be positive\n"
        "deposit nobody 10 -> [runtime] no such account 'nobody'\n"
        "deposit nobody -5 -> [runtime] no such account 'nobody'\n"
        "withdraw x 0 -> [argument] amount must be positive\n"
        "withdraw x -5 -> [argument] amount must be positive\n"
        "withdraw nobody 10 -> [runtime] no such account 'nobody'\n"
        "withdraw nobody -5 -> [runtime] no such account 'nobody'\n"
        "balance nobody -> [runtime] no such account 'nobody'\n"
        "balance x -> 10\n"
    ),
    # Ranking: empty bank, richest first, equal balances ordered by id
    (
        "ranking ->\n"
        "  (no accounts)\n"
        "open m 100 -> ok\n"
        "open d 100 -> ok\n"
        "open z 300 -> ok\n"
        "open a 100 -> ok\n"
        "open k 50 -> ok\n"
        "ranking ->\n"
        "  1. z 300\n"
        "  2. a 100\n"
        "  3. d 100\n"
        "  4. m 100\n"
        "  5. k 50\n"
    ),
    # No arguments: the demo
    (
        "open anna 100 -> ok\n"
        "open ben 1000 -> ok\n"
        "transfer ben anna 250 -> ok\n"
        "ranking ->\n"
        "  1. ben 750\n"
        "  2. anna 350\n"
    ),
]
