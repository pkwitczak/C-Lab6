# C-Lab6

![C](https://img.shields.io/badge/Language-C99-A8B9CC?style=flat&logo=c&logoColor=black)
![Linux](https://img.shields.io/badge/Target-Linux-FCC624?style=flat&logo=linux&logoColor=black)
![GitHub Codespaces](https://img.shields.io/badge/Environment-GitHub%20Codespaces-181717?style=flat&logo=github&logoColor=white)
![Educational](https://img.shields.io/badge/Purpose-Educational-6A5ACD?style=flat)

Szóste laboratorium z języka C, przygotowane do pracy w środowisku GitHub Codespaces.

## Cel laboratorium

Celem zajęć jest zapoznanie studenta z:

- parsowaniem wyrażeń infiksowych metodą rekurencyjnego zstępowania (recursive descent),
- budowaniem drzewa AST z wykorzystaniem wskaźników i `malloc`,
- rekurencyjnym wypisywaniem, obliczaniem i zwalnianiem drzewa,
- priorytetami i łącznością operatorów zapisanymi w gramatyce,
- oddzieleniem analizy leksykalnej (tokenizer) od analizy składniowej (parser),
- łączeniem struktur, unii i wskaźników z Lab 5 w jednym programie.

## Struktura projektu

```text
.
├── .devcontainer/
│   └── devcontainer.json
├── .vscode/
│   ├── launch.json
│   └── tasks.json
├── src/
│   ├── zad01.c
│   ├── zad02.c
│   └── zad03.c
├── tests/
├── build/
├── run_tests.sh
├── Makefile
└── README.md
```

## Budowanie, uruchamianie i testowanie

```bash
make TASK=zad01
make run TASK=zad01
make test TASK=zad01
make all
```

Taski VS Code: `build`, `run`, `test`, `build-all`.

Kod przygotuj w standardzie C99. Kompilacja wykorzystuje flagi:

```text
-std=c99 -Wall -Wextra -Wpedantic -g
```

## Gramatyka

Każda reguła gramatyki odpowiada jednej funkcji parsera.

```text
expression -> term   (('+' | '-') term)*
term       -> factor (('*' | '/') factor)*
factor     -> liczba | '(' expression ')'
```

Priorytet operatorów wynika z zagnieżdżenia reguł: `term` (mnożenie, dzielenie) leży „głębiej” niż `expression` (dodawanie, odejmowanie).

Na tym etapie zakładamy poprawny zapis wyrażeń, bez minusa unarnego i z niezerowym dzielnikiem. Spacje mogą być rozmieszczone dowolnie.

## Zadania

### 1. Parser wyrażeń infiksowych

Plik: `src/zad01.c`.

Program startowy zawiera parser, który czyta tekst bezpośrednio, znak po znaku. Stanem parsera jest wskaźnik `p` na bieżący znak. Węzeł drzewa jest prostą strukturą:

```c
typedef struct Ast {
    char op;             /* '+', '-', '*', '/' albo 'n' dla liczby */
    float value;         /* używane tylko, gdy op == 'n' */
    struct Ast *left;
    struct Ast *right;
} Ast;
```

Przeanalizuj funkcje startowe: `skip_spaces`, `new_ast` (alokacja przez `malloc`), `parse_factor` (liczba przez `strtof` ze wskaźnikiem końca konwersji albo wyrażenie w nawiasie), `print_ast` (notacja prefiksowa) i `free_ast` (rekurencyjne zwalnianie).

```c
static const char *p;

static Ast *parse_expression(void);

static Ast *parse_factor(void) {
    skip_spaces();
    if (*p == '(') {
        p++;
        Ast *inner = parse_expression();
        skip_spaces();
        p++;                       /* pomiń ')' */
        return inner;
    }
    char *end;
    float v = strtof(p, &end);
    p = end;
    return new_ast('n', v, NULL, NULL);
}

static Ast *parse_term(void) {
    return parse_factor();         /* TODO */
}

static Ast *parse_expression(void) {
    return parse_term();           /* TODO */
}
```

Zaimplementuj:

1. `parse_term` zgodnie z regułą `term`. Wczytaj `factor`, a następnie w pętli, dopóki po pominięciu spacji następny znak to `*` lub `/`, zapamiętaj operator, przesuń `p`, wczytaj kolejny `factor` i zbuduj węzeł, którego lewym potomkiem jest dotychczasowe drzewo.
2. `parse_expression` tak samo dla `+` i `-`, z wywołaniami `parse_term`.

W `main` ustaw `p` na tekst, wywołaj `parse_expression`, wypisz drzewo przez `print_ast` i zwolnij je przez `free_ast`. Przetwórz kolejno: `2 * (4 + 3)`, `(7-1)/2`, `10 - 4 - 3` oraz `2 + 3 * 4`.

Operator zapisujemy jako pojedynczy `char`. Nawias pomijamy dokładnie jeden znak naraz.

#### Oczekiwane wyjście

```text
(* 2.0000 (+ 4.0000 3.0000))
(/ (- 7.0000 1.0000) 2.0000)
(- (- 10.0000 4.0000) 3.0000)
(+ 2.0000 (* 3.0000 4.0000))
```

### 2. Dodanie tokenizera

Plik: `src/zad02.c`.

Skopiuj rozwiązanie zadania 1. Oddziel skanowanie tekstu od parsowania: najpierw zamień tekst na tablicę tokenów, a parser niech korzysta z tokenów zamiast ze znaków. Dodaj typy:

```c
typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    float value;     /* dla TOKEN_NUMBER */
    char op;         /* dla TOKEN_OPERATOR */
} Token;
```

Zacznij od uzupełnienia tokenizera. Poniższy zaczątek obsługuje tylko spacje i liczby:

```c
#define MAX_TOKENS 64

size_t tokenize(const char *text, Token *tokens, size_t max_tokens) {
    size_t n = 0;
    const char *s = text;
    while (n + 1 < max_tokens) {
        while (*s == ' ') s++;
        if (*s == '\0') break;
        if (isdigit((unsigned char)*s) || *s == '.') {
            char *end;
            tokens[n].type = TOKEN_NUMBER;
            tokens[n].value = strtof(s, &end);
            s = end;
        }
        /* TODO: '(' ')' oraz operatory + - * / */
        n++;
    }
    tokens[n].type = TOKEN_END;
    return n + 1;
}
```

Dodaj rozpoznawanie nawiasów i operatorów. Funkcja zwraca liczbę tokenów razem z `TOKEN_END`. Sprawdź ją na `2 * (4 + 3.5)`, wypisując tokeny przez `switch` po `type`:
```c
for (size_t i = 0; i < count; i++) {
        switch (tokens[i].type) {
        case TOKEN_NUMBER:
            printf("number: %.4f\n", tokens[i].value);
            break;
        case TOKEN_OPERATOR:
            printf("operator: %c\n", tokens[i].op);
            break;
        case TOKEN_LPAREN:
            printf("lparen\n");
            break;
        case TOKEN_RPAREN:
            printf("rparen\n");
            break;
        case TOKEN_END:
            printf("end\n");
            break;
        }
    }
```

Następnie przerób parser:

1. Zastąp wskaźnik `p` globalną tablicą tokenów i indeksem `pos`.
2. Dodaj funkcje `peek` (bieżący token bez przesuwania) i `next` (bieżący token z przesunięciem).
3. W `parse_factor` sprawdzaj typ tokenu. W `parse_term` i `parse_expression` sprawdzaj `peek()->type == TOKEN_OPERATOR` oraz `peek()->op`.
4. Usuń `skip_spaces`. Spacjami zajmuje się teraz tokenizer.
5. Napisz `Ast *parse_string(const char *text)`, która tokenizuje tekst, zeruje `pos` i zwraca korzeń.

W `main` wypisz tokeny dla `2 * (4 + 3.5)`, a potem drzewa dla czterech wyrażeń z zadania 1.

#### Oczekiwane wyjście

```text
number: 2.0000
operator: *
lparen
number: 4.0000
operator: +
number: 3.5000
rparen
(* 2.0000 (+ 4.0000 3.0000))
(/ (- 7.0000 1.0000) 2.0000)
(- (- 10.0000 4.0000) 3.0000)
(+ 2.0000 (* 3.0000 4.0000))
```

### 3. Parser budujący drzewo z Lab 5

Plik początkowy: `src/zad03.c`.

Zawiera on typy `NodeType`, `Expression`, `NodeData` i `Node`, a `left` i `right` są wskaźnikami `Node *`. Zawiera też `calculate_node` i obliczenia `2 * (4 + 3)` oraz `(7-1)/2` na ręcznie zbudowanych węzłach.

```c
typedef struct Expression {
    char operator;
    struct Node *left;
    struct Node *right;
} Expression;

typedef union {
    float value;
    Expression expression;
} NodeData;
```

Połącz go z parserem i tokenizerem z zadania 2. Zamiast prostej struktury `Ast` parser ma budować węzły `Node`.

1. Skopiuj do programu `Token`, `tokenize`, `peek`, `next` oraz funkcje `parse_factor`, `parse_term` i `parse_expression` z zadania 2.
2. Dodaj funkcje `Node *make_value(float value)`, `Node *make_expression(char operator, Node *left, Node *right)` i `void free_node(Node *node)`. Pierwsze dwie przydzielają węzeł przez `malloc` (rozmiar z `sizeof`) i ustawiają `type` oraz odpowiednie pole unii. `free_node` zwalnia rekurencyjnie najpierw poddrzewa (tylko dla `NODE_EXPRESSION`), a potem sam węzeł.
3. Zmień parser tak, aby zwracał `Node *`. Liczby buduj przez `make_value`, działania przez `make_expression`.
4. Usuń strukturę `Ast`, `print_ast` i `free_ast`. Dodaj `void print_tree(const Node *node)` wypisującą drzewo w notacji prefiksowej, z `type` sprawdzanym przez `switch`.
5. Zachowaj `calculate_node` z Lab 5. Wynik oblicz przez `node.data.value` albo `node.data.expression`, zależnie od `type`.
6. Zastąp ręcznie zbudowane drzewa pętlą: wczytaj linię przez `fgets`. Dla samego `q` zakończ program. W przeciwnym razie zbuduj drzewo przez `parse_string`, wypisz je przez `print_tree`, wypisz wynik z `calculate_node` i zwolnij drzewo przez `free_node`.

Każdy wiersz zakończ znakiem `\n`. Nie wypisuj zaproszeń ani dodatkowych pustych linii. Dla `q` niczego nie wypisuj.

#### Przykład użycia

```text
2 * (4 + 3)
(7-1)/2
10 - 4 - 3
q
```

Program wypisuje:

```text
(* 2.0000 (+ 4.0000 3.0000))
result: 14.0000
(/ (- 7.0000 1.0000) 2.0000)
result: 3.0000
(- (- 10.0000 4.0000) 3.0000)
result: 3.0000
```