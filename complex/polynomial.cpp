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

	friend std::ostream& operator<<(std::ostream& os,
	                                const polynomial& c)
	{
		// for (float f : c.m_terms)
		// 	std::cout << f << '|';
		for (int i = c.m_degree - 1 ; i >= 0 ; i--)
		{
			if (c.m_terms[i] != 0)
			{
				if (c.m_terms[i] == 1)
					os << "X" << ' ';
				else
					os << c.m_terms[i] << "X^" << i << ' ';
			}
		}
		return os;
	}
};

int main(int ac, char *av[])
{
	(void)ac;
	(void)av;
	polynomial P = {2};
	std::cout << P << '\n';
	return 0;
}
