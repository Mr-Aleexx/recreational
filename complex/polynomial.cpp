#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

class polynomial
{
private:
	int m_degree;
	std::vector<float> m_terms;
public:
	polynomial(int degree)
		:m_degree {degree + 1}
	{
		m_terms = std::vector<float>(m_degree, 1);
	}
	polynomial(std::vector<float> terms)
		:m_degree {(int)terms.size()}, m_terms{terms}
	{
	}

	friend std::ostream& operator<<(std::ostream& os,
	                                const polynomial& c)
	{
		// for (float f : c.m_terms)
		// 	std::cout << f << '|';
		int n  = c.m_degree;
		for (int i = 0 ; i < n ; i++)
		{
			if (c.m_terms[i] != 0)
			{
				if (c.m_terms[i] != 1)
					os << c.m_terms[i];
				if (i == n - 2)
					os << "X";
				else if (i == n - 1)
					os << "1";
				else
					os << "X^" << n - i;
				if (i != n - 1
				        && c.m_terms[i + 1] >= 0)
					os << '+';
			}
		}
		return os;
	}
};

int main(int ac, char *av[])
{
	(void)ac;
	(void)av;
	polynomial P = {(std::vector<float>)
	{
		1, -2, 3, 0, 4, 5
	}
	               };
	std::cout << P << '\n';
	return 0;
}
