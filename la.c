#include <stdio.h>
#include <ctype.h>
#include <string.h>

enum TokenType {
    KEYWORD,
    IDENTIFIER,
    CONSTANT,
    OPERATOR,
    SEMICOLON,
    OPENBRACE,
    CLOSEBRACE
};

int main()
{
    int ch;
    char buffer[200];
    int i = 0;
    int braceCount = 0;
    int parenCount = 0;
    int squareCount = 0;
    int line = 1;
    int squareOpenLine = 0;
    FILE *fptr = fopen("eg.c", "r");

    if (fptr == NULL)
    {
        printf("Can't open file.\n");
        return 1;
    }
    while ((ch = fgetc(fptr)) != EOF)
    {
        if (isalpha(ch) || ch == '_')
        {
            buffer[i++] = ch;
            while (isalnum(ch = fgetc(fptr)) || ch == '_')
            {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            i = 0;
            if (ch != EOF)
            {
                ungetc(ch, fptr);
            }

            if (strcmp(buffer, "int") == 0 ||
                strcmp(buffer, "char") == 0 ||
                strcmp(buffer, "float") == 0 ||
                strcmp(buffer, "while") == 0 ||
                strcmp(buffer, "if") == 0 ||
                strcmp(buffer, "else") == 0)
            {
                printf("%s : KEYWORD\n", buffer);
            }
            else
            {
                printf("%s : IDENTIFIER\n", buffer);
            }
        }

        if (isdigit(ch))
        {
            buffer[i++] = ch;
            while (isalnum(ch = fgetc(fptr)))
            {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            i = 0;
            if (ch != EOF)
            {
                ungetc(ch, fptr);
            }

            if (buffer[0] == '0' && (buffer[1] == 'b' || buffer[1] == 'B'))
            {
                int valid = 1;

                if (buffer[2] == '\0')
                {
                    valid = 0;
                }

                for (int j = 2; buffer[j] != '\0'; j++)
                {
                    if (buffer[j] != '0' && buffer[j] != '1')
                    {
                        valid = 0;
                        break;
                    }
                }

                if (valid)
                {
                    printf("%s : CONSTANT (binary)\n", buffer);
                }
                else
                {
                    printf("Error: Invalid binary number (%s)\n", buffer);
                }
            }

            else if (buffer[0] == '0' && (buffer[1] == 'x' || buffer[1] == 'X'))
            {
                int valid = 1;
                if (buffer[2] == '\0')
                {
                    valid = 0;
                }
                for (int j = 2; buffer[j] != '\0'; j++)
                {
                    if (!((buffer[j] >= '0' && buffer[j] <= '9') ||
                          (buffer[j] >= 'a' && buffer[j] <= 'f') ||
                          (buffer[j] >= 'A' && buffer[j] <= 'F')))
                    {
                        valid = 0;
                        break;
                    }
                }

                if (valid)
                {
                    printf("%s : CONSTANT (hexadecimal)\n", buffer);
                }
                else
                {
                    printf("Error: Invalid hexadecimal number (%s)\n", buffer);
                }
            }

            else if (buffer[0] == '0')
            {
                int valid = 1;
                for (int j = 1; buffer[j] != '\0'; j++)
                {
                    if (buffer[j] < '0' || buffer[j] > '7')
                    {
                        valid = 0;
                        break;
                    }
                }

                if (valid)
                {
                    printf("%s : CONSTANT (octal)\n", buffer);
                }
                else
                {
                    printf("Error: Invalid octal number (%s)\n", buffer);
                }
            }

            else
            {
                int valid = 1;
                int hasAlphabet = 0;
                for (int j = 0; buffer[j] != '\0'; j++)
                {
                    if (isalpha(buffer[j]))
                    {
                        hasAlphabet = 1;
                        valid = 0;
                        break;
                    }
                }

                if (hasAlphabet)
                {
                    if (isalpha(buffer[1]))
                    {
                        printf("Error: Variable cannot start with a number\n");
                    }
                    else
                    {
                        printf("Error: Invalid decimal number (%s)\n", buffer);
                    }
                }
                else if (valid)
                {
                    printf("%s : CONSTANT (decimal)\n", buffer);
                }
            }
        }

        if (ch == '-' || ch == '+' || ch == '*' || ch == '/' ||
            ch == '=' || ch == '<' || ch == '>' ||
            ch == '&' || ch == '^')
        {
            printf("%c : OPERATOR\n", ch);
        }

        else if (ch == ';')
        {
            printf("%c : SEMICOLON\n", ch);
        }

        if (ch == '{')
        {
            braceCount++;
        }
        else if (ch == '}')
        {
            braceCount--;
            if (braceCount < 0)
            {
                printf("Error: Extra closing curly brace\n");
                braceCount = 0;
            }
        }

        if (ch == '(')
        {
            parenCount++;
        }
        else if (ch == ')')
        {
            parenCount--;
            if (parenCount < 0)
            {
                printf("Error: Extra closing parenthesis\n");
                parenCount = 0;
            }
        }

        if (ch == '[')
        {
            squareCount++;
            squareOpenLine = line;
        }
        else if (ch == ']')
        {
            if (squareCount > 0)
            {
                if (line != squareOpenLine)
                {
                    printf("Error: Square brackets should be opened and closed on the same line\n");
                }

                squareCount--;
            }
            else
            {
                printf("Error: Extra closing square bracket\n");
            }
        }

        if (ch == '\n')
        {
            line++;
        }
    }

    if (braceCount > 0)
    {
        printf("Error: Missing closing curly brace(s)\n");
    }
    else
    {
        printf("Curly braces are balanced\n");
    }

    if (parenCount > 0)
    {
        printf("Error: Missing closing parenthesis(es)\n");
    }
    else
    {
        printf("Parentheses are balanced\n");
    }

    if (squareCount > 0)
    {
        printf("Error: Missing closing square bracket(s)\n");
    }

    fclose(fptr);
    return 0;
}