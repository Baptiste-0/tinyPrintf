#include "tinyprintf.h"

char *reverse(char *s, int p, int negative)
{
    for (int i = negative; i < (p + negative) / 2; i++)
    {
        char t = s[i];
        s[i] = s[p - 1 - i + negative];
        s[p - 1 - i + negative] = t;
    }
    return s;
}

void my_itoa_base_unsigned(unsigned n, const char *base, int *res)
{
    char *s = malloc(sizeof(char) * 12);
    int size = 0;
    int p = 0;
    if (n == 0)
    {
        putchar('0');
        *res += 1;
        free(s);
        return;
    }
    while (base[++size] != 0)
        ;
    unsigned tmp = n;
    while (tmp != 0)
    {
        unsigned p_base = tmp % size;
        s[p++] = base[p_base];
        tmp = tmp / size;
    }
    s[p] = 0;
    s = reverse(s, p, 0);
    for (int i = 0; i < p; i++)
        putchar(s[i]);
    free(s);
    *res += p;
}

void my_itoa_base(int n, const char *base, int *res)
{
    char *s = malloc(sizeof(char) * 12);
    int size = 0;
    int p = 0;
    if (n == 0)
    {
        putchar('0');
        *res += 1;
        free(s);
        return;
    }
    while (base[++size] != 0)
        ;
    int tmp = n;
    int negative = 0;
    if (n < 0)
    {
        tmp *= -1;
        if (size == 10)
        {
            negative = 1;
            s[p++] = '-';
        }
    }
    while (tmp != 0)
    {
        int p_base = tmp % size;
        s[p++] = base[p_base];
        tmp = tmp / size;
    }
    s[p] = 0;
    s = reverse(s, p, negative);
    for (int i = 0; i < p; i++)
        putchar(s[i]);
    free(s);
    *res += p;
}

void print_s(char *s, int *res)
{
    for (int i = 0; s[i] != 0; i++)
    {
        putchar(s[i]);
        *res += 1;
    }
}

void tswitch(const char *format, size_t i, va_list ap, int *res)
{
    switch (format[i])
    {
    case 'x':
        my_itoa_base(va_arg(ap, int), "0123456789abcdef", res);
        break;
    case 'o':
        my_itoa_base(va_arg(ap, int), "01234567", res);
        break;
    case 'c':
        *res += 1;
        putchar(va_arg(ap, int));
        break;
    case 's':
        print_s(va_arg(ap, char *), res);
        break;
    case 'u':
        my_itoa_base_unsigned(va_arg(ap, unsigned), "0123456789", res);
        break;
    case 'd':
        my_itoa_base(va_arg(ap, int), "0123456789", res);
        break;
    case '%':
        putchar('%');
        *res += 1;
        break;
    default:
        putchar('%');
        putchar(format[i]);
        *res += 2;
    }
}

int tinyprintf(const char *format, ...)
{
    va_list ap;
    int res = 0;

    va_start(ap, format);
    for (size_t i = 0; format[i] != 0; i++)
    {
        if (format[i] == '%')
        {
            if (format[i + 1] != 0)
            {
                tswitch(format, i + 1, ap, &res);
                i++;
            }
            else
            {
                putchar(format[i]);
                res++;
            }
        }
        else
        {
            putchar(format[i]);
            res++;
        }
    }
    va_end(ap);
    return res;
}
