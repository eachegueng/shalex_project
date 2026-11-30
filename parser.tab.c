/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     TOKEN_COIN = 258,
     TOKEN_STAR = 259,
     TOKEN_PLAYER = 260,
     TOKEN_MUSHROOM = 261,
     TOKEN_ONEUP = 262,
     TOKEN_POISON = 263,
     TOKEN_WARP = 264,
     TOKEN_LEVEL = 265,
     TOKEN_BOX = 266,
     TOKEN_FLAG = 267,
     TOKEN_PIPE = 268,
     TOKEN_EQ = 269,
     TOKEN_NEQ = 270,
     TOKEN_LEQ = 271,
     TOKEN_GEQ = 272,
     TOKEN_ID = 273,
     TOKEN_STRING = 274,
     TOKEN_COMMENT_LINE = 275,
     TOKEN_COMMENT_MULTI = 276,
     TOKEN_NUM_INT = 277,
     TOKEN_NUM_FLOAT = 278,
     TOKEN_BOOL_LITERAL = 279
   };
#endif
/* Tokens.  */
#define TOKEN_COIN 258
#define TOKEN_STAR 259
#define TOKEN_PLAYER 260
#define TOKEN_MUSHROOM 261
#define TOKEN_ONEUP 262
#define TOKEN_POISON 263
#define TOKEN_WARP 264
#define TOKEN_LEVEL 265
#define TOKEN_BOX 266
#define TOKEN_FLAG 267
#define TOKEN_PIPE 268
#define TOKEN_EQ 269
#define TOKEN_NEQ 270
#define TOKEN_LEQ 271
#define TOKEN_GEQ 272
#define TOKEN_ID 273
#define TOKEN_STRING 274
#define TOKEN_COMMENT_LINE 275
#define TOKEN_COMMENT_MULTI 276
#define TOKEN_NUM_INT 277
#define TOKEN_NUM_FLOAT 278
#define TOKEN_BOOL_LITERAL 279




/* Copy the first part of user declarations.  */
#line 1 "parser.y"

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylex(void);
extern int yylineno;
extern char *yytext;
extern FILE *yyin;

void yyerror(const char *s);
int tiene_errores = 0;

/* =========================================================================
 * 1. TABLA DE SÍMBOLOS Y ESTRUCTURA DEL AST
 * ========================================================================= */

typedef struct Symbol {
    char name[50];
    char type[20];
    struct Symbol *next;
} Symbol;

Symbol *symbolTable = NULL;

void addSymbol(const char *name, const char *type) {
    Symbol *curr = symbolTable;
    while (curr) {
        if (strcmp(curr->name, name) == 0) return;
        curr = curr->next;
    }
    Symbol *newSym = (Symbol *)malloc(sizeof(Symbol));
    strncpy(newSym->name, name, 49);
    strncpy(newSym->type, type, 19);
    newSym->next = symbolTable;
    symbolTable = newSym;
}

typedef enum {
    NODE_PROGRAM,
    NODE_INT,
    NODE_FLOAT,
    NODE_PLAYER,
    NODE_DECLARATION,
    NODE_ASSIGNMENT,
    NODE_IF,
    NODE_IF_ELSE,
    NODE_WHILE,
    NODE_FOR_LEVEL,
    NODE_READ,
    NODE_WRITE,
    NODE_PIPE,
    NODE_BIN_OP,
    NODE_VAR,
    NODE_LITERAL,
    NODE_BLOCK,
    NODE_COMMENT_LINE,
    NODE_COMMENT_MULTI,
    NODE_PAREN
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char label[100];
    char var_name[50];
    char value_str[2048];
    char op_symbol[10];
    
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *cond;
    struct ASTNode *body;
    struct ASTNode *else_body;
    struct ASTNode *init;
    struct ASTNode *step;
    
    struct ASTNode **children;
    int child_count;
} ASTNode;

ASTNode *ast_root = NULL;

ASTNode *createNode(NodeType type, const char *label) {
    ASTNode *node = (ASTNode *)calloc(1, sizeof(ASTNode));
    node->type = type;
    if (label) strncpy(node->label, label, 99);
    return node;
}

void addChild(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;
    parent->child_count++;
    parent->children = (ASTNode **)realloc(parent->children, sizeof(ASTNode *) * parent->child_count);
    parent->children[parent->child_count - 1] = child;
}

/* =========================================================================
 * 2. TRADUCCIÓN A LENGUAJE URIO (.urio)
 * ========================================================================= */

void print_indent(FILE *out, int indent) {
    for (int i = 0; i < indent; i++) {
        fprintf(out, "    "); // 4 espacios por nivel de sangría
    }
}

void generar_codigo_ulorio(ASTNode *node, FILE *out, int indent) {
    if (!node || !out) return;

    switch (node->type) {
        case NODE_PROGRAM:
        case NODE_BLOCK:
            for (int i = 0; i < node->child_count; i++) {
                generar_codigo_ulorio(node->children[i], out, indent);
            }
            break;

        case NODE_COMMENT_LINE:
            print_indent(out, indent);
            fprintf(out, "//%s\n\n", node->value_str);
            break;

        case NODE_COMMENT_MULTI:
            fprintf(out, "\n");
            print_indent(out, indent);
            fprintf(out, "/*%s*/\n", node->value_str);
            break;

        case NODE_INT:
            print_indent(out, indent);
            fprintf(out, "entero %s = %s;\n", node->var_name, node->value_str);
            break;

        case NODE_FLOAT:
            print_indent(out, indent);
            fprintf(out, "real %s = %s;\n", node->var_name, node->value_str);
            break;

        case NODE_PLAYER:
            print_indent(out, indent);
            fprintf(out, "crear %s = '%s';\n", node->var_name, node->value_str);
            break;

        case NODE_DECLARATION:
            print_indent(out, indent);
            fprintf(out, "crear %s = %s;\n", node->var_name, node->value_str);
            break;

        case NODE_ASSIGNMENT:
            print_indent(out, indent);
            fprintf(out, "%s = ", node->var_name);
            generar_codigo_ulorio(node->left, out, 0);
            fprintf(out, ";\n");
            break;

        case NODE_IF:
            print_indent(out, indent);
            fprintf(out, "si (");
            generar_codigo_ulorio(node->cond, out, 0);
            fprintf(out, ") [\n");
            generar_codigo_ulorio(node->body, out, indent + 1);
            print_indent(out, indent);
            fprintf(out, "]\n\n");
            break;

        case NODE_IF_ELSE:
            print_indent(out, indent);
            fprintf(out, "si (");
            generar_codigo_ulorio(node->cond, out, 0);
            fprintf(out, ") [\n");
            generar_codigo_ulorio(node->body, out, indent + 1);
            print_indent(out, indent);
            fprintf(out, "] sino ");
            if (node->else_body && (node->else_body->type == NODE_IF || node->else_body->type == NODE_IF_ELSE)) {
                fprintf(out, "si (");
                generar_codigo_ulorio(node->else_body->cond, out, 0);
                fprintf(out, ") [\n");
                generar_codigo_ulorio(node->else_body->body, out, indent + 1);
                print_indent(out, indent);
                fprintf(out, "]");
                if (node->else_body->else_body) {
                    fprintf(out, " sino [\n");
                    generar_codigo_ulorio(node->else_body->else_body, out, indent + 1);
                    print_indent(out, indent);
                    fprintf(out, "]\n\n");
                } else {
                    fprintf(out, "\n\n");
                }
            } else {
                fprintf(out, "[\n");
                generar_codigo_ulorio(node->else_body, out, indent + 1);
                print_indent(out, indent);
                fprintf(out, "]\n\n");
            }
            break;

        case NODE_WHILE:
            fprintf(out, "\n");
            print_indent(out, indent);
            fprintf(out, "mientras (");
            generar_codigo_ulorio(node->cond, out, 0);
            fprintf(out, ") [\n");
            generar_codigo_ulorio(node->body, out, indent + 1);
            print_indent(out, indent);
            fprintf(out, "]\n");
            break;

        case NODE_FOR_LEVEL:
            generar_codigo_ulorio(node->init, out, indent);
            print_indent(out, indent);
            fprintf(out, "mientras (");
            generar_codigo_ulorio(node->cond, out, 0);
            fprintf(out, ") [\n");
            generar_codigo_ulorio(node->body, out, indent + 1);
            generar_codigo_ulorio(node->step, out, indent + 1);
            print_indent(out, indent);
            fprintf(out, "]\n");
            break;

        case NODE_READ:
            fprintf(out, "\n");
            print_indent(out, indent);
            fprintf(out, "leer(%s);\n\n", node->var_name);
            break;

        case NODE_WRITE:
            print_indent(out, indent);
            fprintf(out, "mostrar(");
            generar_codigo_ulorio(node->left, out, 0);
            fprintf(out, ");\n");
            break;

        case NODE_PIPE:
            print_indent(out, indent);
            fprintf(out, "mostrar(%s);\n", node->var_name);
            break;

        case NODE_BIN_OP:
            generar_codigo_ulorio(node->left, out, 0);
            fprintf(out, " %s ", node->op_symbol);
            generar_codigo_ulorio(node->right, out, 0);
            break;

        case NODE_VAR:
            fprintf(out, "%s", node->var_name);
            break;

        case NODE_LITERAL:
            fprintf(out, "%s", node->value_str);
            break;

        case NODE_PAREN:
            fprintf(out, "(");
            generar_codigo_ulorio(node->left, out, 0);
            fprintf(out, ")");
            break;

        default:
            break;
    }
}



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 270 "parser.y"
{
    int int_val;
    float float_val;
    char *str_val;
    struct ASTNode *ast_node;
}
/* Line 193 of yacc.c.  */
#line 416 "parser.tab.c"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 429 "parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  34
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   272

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  37
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  16
/* YYNRULES -- Number of rules.  */
#define YYNRULES  46
/* YYNRULES -- Number of states.  */
#define YYNSTATES  124

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   279

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      27,    28,    35,    33,     2,    34,     2,    36,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      31,    26,    32,    25,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    29,     2,    30,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint8 yyprhs[] =
{
       0,     0,     3,     5,     8,    10,    12,    14,    16,    18,
      20,    22,    24,    26,    30,    33,    39,    45,    51,    56,
      60,    69,    70,    75,    78,    87,    95,   106,   117,   123,
     129,   133,   137,   141,   145,   149,   153,   157,   161,   163,
     167,   171,   173,   177,   179,   181,   183
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      38,     0,    -1,    39,    -1,    39,    40,    -1,    40,    -1,
      41,    -1,    42,    -1,    44,    -1,    46,    -1,    47,    -1,
      48,    -1,    20,    -1,    21,    -1,    13,    18,    25,    -1,
       1,    25,    -1,     3,    18,    26,    22,    25,    -1,     4,
      18,    26,    23,    25,    -1,     5,    18,    26,    19,    25,
      -1,    18,    26,    50,    25,    -1,    18,    26,    50,    -1,
       6,    27,    49,    28,    29,    39,    30,    45,    -1,    -1,
       8,    29,    39,    30,    -1,     8,    40,    -1,     7,    27,
      49,    28,    29,    39,    30,    45,    -1,     9,    27,    49,
      28,    29,    39,    30,    -1,    10,    27,    41,    49,    25,
      43,    28,    29,    39,    30,    -1,    10,    27,    41,    49,
      25,    42,    28,    29,    39,    30,    -1,    11,    27,    18,
      28,    25,    -1,    12,    27,    50,    28,    25,    -1,    50,
      16,    50,    -1,    50,    17,    50,    -1,    50,    14,    50,
      -1,    50,    15,    50,    -1,    50,    31,    50,    -1,    50,
      32,    50,    -1,    50,    33,    51,    -1,    50,    34,    51,
      -1,    51,    -1,    51,    35,    52,    -1,    51,    36,    52,
      -1,    52,    -1,    27,    50,    28,    -1,    18,    -1,    22,
      -1,    23,    -1,    24,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   296,   296,   305,   311,   321,   322,   323,   324,   325,
     326,   327,   333,   339,   345,   352,   360,   368,   380,   391,
     402,   419,   420,   423,   428,   445,   451,   459,   470,   480,
     488,   495,   502,   509,   516,   523,   533,   540,   547,   551,
     558,   565,   569,   574,   581,   586,   591
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "TOKEN_COIN", "TOKEN_STAR",
  "TOKEN_PLAYER", "TOKEN_MUSHROOM", "TOKEN_ONEUP", "TOKEN_POISON",
  "TOKEN_WARP", "TOKEN_LEVEL", "TOKEN_BOX", "TOKEN_FLAG", "TOKEN_PIPE",
  "TOKEN_EQ", "TOKEN_NEQ", "TOKEN_LEQ", "TOKEN_GEQ", "TOKEN_ID",
  "TOKEN_STRING", "TOKEN_COMMENT_LINE", "TOKEN_COMMENT_MULTI",
  "TOKEN_NUM_INT", "TOKEN_NUM_FLOAT", "TOKEN_BOOL_LITERAL", "'?'", "'='",
  "'('", "')'", "'['", "']'", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'",
  "$accept", "programa", "lista_instrucciones", "instruccion",
  "declaracion", "asignacion", "asignacion_sin_q", "condicional",
  "bloques_alternativos", "ciclo", "lectura", "escritura", "condicion",
  "expresion", "termino", "factor", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,    63,    61,    40,    41,    91,
      93,    60,    62,    43,    45,    42,    47
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    37,    38,    39,    39,    40,    40,    40,    40,    40,
      40,    40,    40,    40,    40,    41,    41,    41,    42,    43,
      44,    45,    45,    45,    45,    46,    46,    46,    47,    48,
      49,    49,    49,    49,    49,    49,    50,    50,    50,    51,
      51,    51,    52,    52,    52,    52,    52
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     2,     5,     5,     5,     4,     3,
       8,     0,     4,     2,     8,     7,    10,    10,     5,     5,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     3,
       3,     1,     3,     1,     1,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    11,    12,     0,     0,     4,     5,     6,     7,
       8,     9,    10,    14,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     1,     3,     0,     0,     0,    43,
      44,    45,    46,     0,     0,     0,    38,    41,     0,     0,
       0,     0,    13,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    18,    15,    16,    17,    42,     0,    32,
      33,    30,    31,    34,    35,    36,    37,    39,    40,     0,
       0,    28,    29,     0,     0,     0,     0,     0,    21,    25,
       0,     0,     0,     0,     0,    20,    19,     0,     0,     0,
       0,    23,     0,     0,     0,     0,    27,    26,     0,    22,
       0,     0,    21,    24
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,    14,    15,    16,    17,    18,    97,    19,   105,    20,
      21,    22,    44,    45,    46,    47
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -72
static const yytype_int16 yypact[] =
{
     251,   -22,     5,    11,    20,    17,    38,    41,    48,    49,
      59,    54,   -72,   -72,    81,   230,   -72,   -72,   -72,   -72,
     -72,   -72,   -72,   -72,    57,    58,    60,    -3,    -3,    37,
      67,    -3,    62,    -3,   -72,   -72,    66,    68,    71,   -72,
     -72,   -72,   -72,    -3,    64,    -6,   -30,   -72,    65,    -3,
      77,    33,   -72,    25,    69,    70,    87,    36,    84,    -3,
      -3,    -3,    -3,    -3,    -3,    -3,    -3,    -3,    -3,    85,
      90,    92,    95,   -72,   -72,   -72,   -72,   -72,   251,   -21,
     -21,   -21,   -21,   -21,   -21,   -30,   -30,   -72,   -72,   251,
      78,   -72,   -72,    42,    98,    96,    99,   106,     9,   -72,
      -3,   107,   108,   112,   208,   -72,    25,   251,   251,    -3,
     251,   -72,   120,   142,   114,   164,   -72,   -72,   115,   -72,
     251,   186,     9,   -72
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -72,   -72,   -71,   -15,   127,    45,   -72,   -72,    27,   -72,
     -72,   -72,   -27,   -29,    -9,     6
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -3
static const yytype_int8 yytable[] =
{
      35,    48,    51,    23,    53,    67,    68,    93,    59,    60,
      61,    62,    65,    66,    57,    39,   103,   104,    94,    40,
      41,    42,    70,    24,    43,    63,    64,    65,    66,    25,
      79,    80,    81,    82,    83,    84,   112,   113,    26,   115,
       2,     3,     4,     1,    27,     2,     3,     4,     5,   121,
      73,     6,     7,     8,     9,    10,    85,    86,    65,    66,
      11,    72,    12,    13,    77,    28,    65,    66,    29,    65,
      66,   106,    98,    87,    88,    30,    31,    32,    35,    35,
      33,    34,   114,    36,    37,    50,    38,    52,    54,   111,
      56,    55,    58,    69,    74,    75,    95,    35,    35,     1,
      35,     2,     3,     4,     5,    71,    35,     6,     7,     8,
       9,    10,    76,    78,    89,    90,    11,    91,    12,    13,
      92,     1,   100,     2,     3,     4,     5,   101,    99,     6,
       7,     8,     9,    10,   102,    96,   107,   108,    11,   109,
      12,    13,   118,     1,   120,     2,     3,     4,     5,   123,
     116,     6,     7,     8,     9,    10,    49,     0,     0,     0,
      11,     0,    12,    13,     0,     1,     0,     2,     3,     4,
       5,     0,   117,     6,     7,     8,     9,    10,     0,     0,
       0,     0,    11,     0,    12,    13,     0,     1,     0,     2,
       3,     4,     5,     0,   119,     6,     7,     8,     9,    10,
       0,     0,     0,     0,    11,     0,    12,    13,     0,     1,
       0,     2,     3,     4,     5,     0,   122,     6,     7,     8,
       9,    10,     0,     0,     0,     0,    11,     0,    12,    13,
      -2,     1,     0,     2,     3,     4,     5,   110,     0,     6,
       7,     8,     9,    10,     0,     0,     0,     0,    11,     0,
      12,    13,     1,     0,     2,     3,     4,     5,     0,     0,
       6,     7,     8,     9,    10,     0,     0,     0,     0,    11,
       0,    12,    13
};

static const yytype_int8 yycheck[] =
{
      15,    28,    31,    25,    33,    35,    36,    78,    14,    15,
      16,    17,    33,    34,    43,    18,     7,     8,    89,    22,
      23,    24,    49,    18,    27,    31,    32,    33,    34,    18,
      59,    60,    61,    62,    63,    64,   107,   108,    18,   110,
       3,     4,     5,     1,    27,     3,     4,     5,     6,   120,
      25,     9,    10,    11,    12,    13,    65,    66,    33,    34,
      18,    28,    20,    21,    28,    27,    33,    34,    27,    33,
      34,   100,    30,    67,    68,    27,    27,    18,    93,    94,
      26,     0,   109,    26,    26,    18,    26,    25,    22,   104,
      19,    23,    28,    28,    25,    25,    18,   112,   113,     1,
     115,     3,     4,     5,     6,    28,   121,     9,    10,    11,
      12,    13,    25,    29,    29,    25,    18,    25,    20,    21,
      25,     1,    26,     3,     4,     5,     6,    28,    30,     9,
      10,    11,    12,    13,    28,    90,    29,    29,    18,    27,
      20,    21,    28,     1,    29,     3,     4,     5,     6,   122,
      30,     9,    10,    11,    12,    13,    29,    -1,    -1,    -1,
      18,    -1,    20,    21,    -1,     1,    -1,     3,     4,     5,
       6,    -1,    30,     9,    10,    11,    12,    13,    -1,    -1,
      -1,    -1,    18,    -1,    20,    21,    -1,     1,    -1,     3,
       4,     5,     6,    -1,    30,     9,    10,    11,    12,    13,
      -1,    -1,    -1,    -1,    18,    -1,    20,    21,    -1,     1,
      -1,     3,     4,     5,     6,    -1,    30,     9,    10,    11,
      12,    13,    -1,    -1,    -1,    -1,    18,    -1,    20,    21,
       0,     1,    -1,     3,     4,     5,     6,    29,    -1,     9,
      10,    11,    12,    13,    -1,    -1,    -1,    -1,    18,    -1,
      20,    21,     1,    -1,     3,     4,     5,     6,    -1,    -1,
       9,    10,    11,    12,    13,    -1,    -1,    -1,    -1,    18,
      -1,    20,    21
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     1,     3,     4,     5,     6,     9,    10,    11,    12,
      13,    18,    20,    21,    38,    39,    40,    41,    42,    44,
      46,    47,    48,    25,    18,    18,    18,    27,    27,    27,
      27,    27,    18,    26,     0,    40,    26,    26,    26,    18,
      22,    23,    24,    27,    49,    50,    51,    52,    49,    41,
      18,    50,    25,    50,    22,    23,    19,    50,    28,    14,
      15,    16,    17,    31,    32,    33,    34,    35,    36,    28,
      49,    28,    28,    25,    25,    25,    25,    28,    29,    50,
      50,    50,    50,    50,    50,    51,    51,    52,    52,    29,
      25,    25,    25,    39,    39,    18,    42,    43,    30,    30,
      26,    28,    28,     7,     8,    45,    50,    29,    29,    27,
      29,    40,    39,    39,    49,    39,    30,    30,    28,    30,
      29,    39,    30,    45
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 296 "parser.y"
    {
        ast_root = createNode(NODE_PROGRAM, "PROGRAMA");
        ast_root->children = (yyvsp[(1) - (1)].ast_node)->children;
        ast_root->child_count = (yyvsp[(1) - (1)].ast_node)->child_count;
        (yyval.ast_node) = ast_root;
    ;}
    break;

  case 3:
#line 305 "parser.y"
    {
        if ((yyvsp[(2) - (2)].ast_node) != NULL) {
            addChild((yyvsp[(1) - (2)].ast_node), (yyvsp[(2) - (2)].ast_node));
        }
        (yyval.ast_node) = (yyvsp[(1) - (2)].ast_node);
    ;}
    break;

  case 4:
#line 311 "parser.y"
    {
        ASTNode *block = createNode(NODE_BLOCK, "BLOQUE");
        if ((yyvsp[(1) - (1)].ast_node) != NULL) {
            addChild(block, (yyvsp[(1) - (1)].ast_node));
        }
        (yyval.ast_node) = block;
    ;}
    break;

  case 5:
#line 321 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 6:
#line 322 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 7:
#line 323 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 8:
#line 324 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 9:
#line 325 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 10:
#line 326 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 11:
#line 327 "parser.y"
    {
        ASTNode *node = createNode(NODE_COMMENT_LINE, "COMENTARIO_LINEA");
        strncpy(node->value_str, (yyvsp[(1) - (1)].str_val), 2047);
        free((yyvsp[(1) - (1)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 12:
#line 333 "parser.y"
    {
        ASTNode *node = createNode(NODE_COMMENT_MULTI, "COMENTARIO_MULTI");
        strncpy(node->value_str, (yyvsp[(1) - (1)].str_val), 2047);
        free((yyvsp[(1) - (1)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 13:
#line 339 "parser.y"
    {
        ASTNode *node = createNode(NODE_PIPE, "PIPE");
        strncpy(node->var_name, (yyvsp[(2) - (3)].str_val), 49);
        free((yyvsp[(2) - (3)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 14:
#line 345 "parser.y"
    {
        yyerrok;
        (yyval.ast_node) = NULL;
    ;}
    break;

  case 15:
#line 352 "parser.y"
    {
        addSymbol((yyvsp[(2) - (5)].str_val), "INT");
        ASTNode *node = createNode(NODE_INT, "DECLARACION_INT");
        strncpy(node->var_name, (yyvsp[(2) - (5)].str_val), 49);
        snprintf(node->value_str, 49, "%d", (yyvsp[(4) - (5)].int_val));
        free((yyvsp[(2) - (5)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 16:
#line 360 "parser.y"
    {
        addSymbol((yyvsp[(2) - (5)].str_val), "FLOAT");
        ASTNode *node = createNode(NODE_FLOAT, "DECLARACION_FLOAT");
        strncpy(node->var_name, (yyvsp[(2) - (5)].str_val), 49);
        snprintf(node->value_str, 49, "%.2f", (yyvsp[(4) - (5)].float_val));
        free((yyvsp[(2) - (5)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 17:
#line 368 "parser.y"
    {
        addSymbol((yyvsp[(2) - (5)].str_val), "PLAYER");
        ASTNode *node = createNode(NODE_PLAYER, "DECLARACION_PLAYER");
        strncpy(node->var_name, (yyvsp[(2) - (5)].str_val), 49);
        strncpy(node->value_str, (yyvsp[(4) - (5)].str_val), 99);
        free((yyvsp[(2) - (5)].str_val));
        free((yyvsp[(4) - (5)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 18:
#line 380 "parser.y"
    {
        addSymbol((yyvsp[(1) - (4)].str_val), "VAR");
        ASTNode *node = createNode(NODE_ASSIGNMENT, "ASIGNACION");
        strncpy(node->var_name, (yyvsp[(1) - (4)].str_val), 49);
        node->left = (yyvsp[(3) - (4)].ast_node);
        free((yyvsp[(1) - (4)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 19:
#line 391 "parser.y"
    {
        addSymbol((yyvsp[(1) - (3)].str_val), "VAR");
        ASTNode *node = createNode(NODE_ASSIGNMENT, "ASIGNACION");
        strncpy(node->var_name, (yyvsp[(1) - (3)].str_val), 49);
        node->left = (yyvsp[(3) - (3)].ast_node);
        free((yyvsp[(1) - (3)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 20:
#line 402 "parser.y"
    {
        if ((yyvsp[(8) - (8)].ast_node) == NULL) {
            ASTNode *node = createNode(NODE_IF, "MUSHROOM_IF");
            node->cond = (yyvsp[(3) - (8)].ast_node);
            node->body = (yyvsp[(6) - (8)].ast_node);
            (yyval.ast_node) = node;
        } else {
            ASTNode *node = createNode(NODE_IF_ELSE, "MUSHROOM_IF_ELSE");
            node->cond = (yyvsp[(3) - (8)].ast_node);
            node->body = (yyvsp[(6) - (8)].ast_node);
            node->else_body = (yyvsp[(8) - (8)].ast_node);
            (yyval.ast_node) = node;
        }
    ;}
    break;

  case 21:
#line 419 "parser.y"
    { (yyval.ast_node) = NULL; ;}
    break;

  case 22:
#line 420 "parser.y"
    {
        (yyval.ast_node) = (yyvsp[(3) - (4)].ast_node);
    ;}
    break;

  case 23:
#line 423 "parser.y"
    {
        ASTNode *block = createNode(NODE_BLOCK, "BLOQUE");
        addChild(block, (yyvsp[(2) - (2)].ast_node));
        (yyval.ast_node) = block;
    ;}
    break;

  case 24:
#line 428 "parser.y"
    {
        if ((yyvsp[(8) - (8)].ast_node) == NULL) {
            ASTNode *node = createNode(NODE_IF, "ONEUP_IF");
            node->cond = (yyvsp[(3) - (8)].ast_node);
            node->body = (yyvsp[(6) - (8)].ast_node);
            (yyval.ast_node) = node;
        } else {
            ASTNode *node = createNode(NODE_IF_ELSE, "ONEUP_IF_ELSE");
            node->cond = (yyvsp[(3) - (8)].ast_node);
            node->body = (yyvsp[(6) - (8)].ast_node);
            node->else_body = (yyvsp[(8) - (8)].ast_node);
            (yyval.ast_node) = node;
        }
    ;}
    break;

  case 25:
#line 445 "parser.y"
    {
        ASTNode *node = createNode(NODE_WHILE, "WARP_WHILE");
        node->cond = (yyvsp[(3) - (7)].ast_node);
        node->body = (yyvsp[(6) - (7)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 26:
#line 451 "parser.y"
    {
        ASTNode *node = createNode(NODE_FOR_LEVEL, "LEVEL_FOR");
        node->init = (yyvsp[(3) - (10)].ast_node);
        node->cond = (yyvsp[(4) - (10)].ast_node);
        node->step = (yyvsp[(6) - (10)].ast_node);
        node->body = (yyvsp[(9) - (10)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 27:
#line 459 "parser.y"
    {
        ASTNode *node = createNode(NODE_FOR_LEVEL, "LEVEL_FOR");
        node->init = (yyvsp[(3) - (10)].ast_node);
        node->cond = (yyvsp[(4) - (10)].ast_node);
        node->step = (yyvsp[(6) - (10)].ast_node);
        node->body = (yyvsp[(9) - (10)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 28:
#line 470 "parser.y"
    {
        addSymbol((yyvsp[(3) - (5)].str_val), "VAR");
        ASTNode *node = createNode(NODE_READ, "BOX_READ");
        strncpy(node->var_name, (yyvsp[(3) - (5)].str_val), 49);
        free((yyvsp[(3) - (5)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 29:
#line 480 "parser.y"
    {
        ASTNode *node = createNode(NODE_WRITE, "FLAG_WRITE");
        node->left = (yyvsp[(3) - (5)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 30:
#line 488 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_LEQ");
        strncpy(node->op_symbol, "<=", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 31:
#line 495 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_GEQ");
        strncpy(node->op_symbol, ">=", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 32:
#line 502 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_EQ");
        strncpy(node->op_symbol, "==", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 33:
#line 509 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_NEQ");
        strncpy(node->op_symbol, "!=", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 34:
#line 516 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_LT");
        strncpy(node->op_symbol, "<", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 35:
#line 523 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "OP_GT");
        strncpy(node->op_symbol, ">", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 36:
#line 533 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "SUMA");
        strncpy(node->op_symbol, "+", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 37:
#line 540 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "RESTA");
        strncpy(node->op_symbol, "-", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 38:
#line 547 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 39:
#line 551 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "MULT");
        strncpy(node->op_symbol, "*", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 40:
#line 558 "parser.y"
    {
        ASTNode *node = createNode(NODE_BIN_OP, "DIV");
        strncpy(node->op_symbol, "/", 9);
        node->left = (yyvsp[(1) - (3)].ast_node);
        node->right = (yyvsp[(3) - (3)].ast_node);
        (yyval.ast_node) = node;
    ;}
    break;

  case 41:
#line 565 "parser.y"
    { (yyval.ast_node) = (yyvsp[(1) - (1)].ast_node); ;}
    break;

  case 42:
#line 569 "parser.y"
    { 
        ASTNode *node = createNode(NODE_PAREN, "PARENS");
        node->left = (yyvsp[(2) - (3)].ast_node);
        (yyval.ast_node) = node; 
    ;}
    break;

  case 43:
#line 574 "parser.y"
    {
        addSymbol((yyvsp[(1) - (1)].str_val), "VAR");
        ASTNode *node = createNode(NODE_VAR, "VARIABLE");
        strncpy(node->var_name, (yyvsp[(1) - (1)].str_val), 49);
        free((yyvsp[(1) - (1)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 44:
#line 581 "parser.y"
    {
        ASTNode *node = createNode(NODE_LITERAL, "INT");
        snprintf(node->value_str, 49, "%d", (yyvsp[(1) - (1)].int_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 45:
#line 586 "parser.y"
    {
        ASTNode *node = createNode(NODE_LITERAL, "FLOAT");
        snprintf(node->value_str, 49, "%.2f", (yyvsp[(1) - (1)].float_val));
        (yyval.ast_node) = node;
    ;}
    break;

  case 46:
#line 591 "parser.y"
    {
        ASTNode *node = createNode(NODE_LITERAL, "BOOL");
        strncpy(node->value_str, (yyvsp[(1) - (1)].str_val), 49);
        free((yyvsp[(1) - (1)].str_val));
        (yyval.ast_node) = node;
    ;}
    break;


/* Line 1267 of yacc.c.  */
#line 2187 "parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 599 "parser.y"


/* =========================================================================
 * 5. CÓDIGO C INTEGRADO Y MAIN
 * ========================================================================= */

void yyerror(const char *s) {
    tiene_errores = 1;
    fprintf(stderr, "[ERROR SINTÁCTICO]: %s cerca de '%s' en la línea %d\n", s, yytext, yylineno);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Uso: %s <archivo_entrada.sa>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error al abrir el archivo .sa de entrada");
        return 1;
    }

    yyin = input_file;

    printf("Iniciando análisis léxico y sintáctico del archivo '%s'...\n", argv[1]);

    yyparse();

    if (tiene_errores) {
        printf("Advertencia: El archivo contiene errores sintácticos en las líneas indicadas arriba.\n");
        printf("Generando archivo 'salida.urio' con las instrucciones válidas analizadas...\n");
    } else {
        printf("¡Análisis sintáctico completado con éxito!\n");
    }

    FILE *out_file = fopen("salida.urio", "w");
    if (!out_file) {
        perror("Error al crear el archivo destino .urio");
        fclose(input_file);
        return 1;
    }

    if (ast_root != NULL) {
        generar_codigo_ulorio(ast_root, out_file, 0);
    }

    fclose(out_file);
    printf("Archivo 'salida.urio' exportado correctamente.\n");

    fclose(input_file);
    return 0;
}

