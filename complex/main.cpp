#include <iostream>
#include <cmath>
#include <vector>
#include <random>

class Complex
{
private:
	float m_re;
	float m_im;

public:
	Complex(float re, float im)
		: m_re{re}, m_im{im}
	{}
	Complex()
		:m_re{0}, m_im{0}
	{}

	friend std::ostream& operator<<(std::ostream& os,
	                                const Complex& c)
	{
		if (c.m_re == 0 && c.m_im == 0)
			return os << '0';

		if (c.m_re != 0)
			os << c.m_re;

		if (c.m_im != 0)
		{
			if (c.m_re != 0)
				os << (c.m_im > 0 ? "+" : "-");
			else if (c.m_im < 0)
				os << '-';

			double im = c.m_im;
			if (im < 0)
				im = -im;

			if (im != 1)
				os << im;

			os << 'i';
		}
		return os;
	}

	void add(Complex &c)
	{
		m_re += c.m_re;
		m_im += c.m_im;
	}
	void sub(Complex &c)
	{
		m_re -= c.m_re;
		m_im -= c.m_im;
	}
	Complex mult(const Complex &c)
	{
		// (a + ib)(a' + ib') = aa' + aib' + a'ib - bb'
		// 					  = aa' - bb' + i(ab' + a'b)
		float re = m_re * c.m_re - m_im * c.m_im;
		float im = m_re * c.m_im + c.m_re * m_im;
		return Complex{re, im};
	}
	Complex div(const Complex &c)
	{
		//(a + ib)(a' + ib') = (a + ib)(a' - ib')/(a' + ib')(a' - ib')
		// 					 = (a + ib)(a' - ib')/mod(c)
		Complex numerator = this->mult(c.conjugate());
		float module =  std::pow(c.module(), 2);
		numerator.m_re /= module;
		numerator.m_im /= module;
		return numerator;
	}
	float module() const
	{
		return std::sqrt(std::pow(m_re, 2) + std::pow(m_im, 2));
	}
	Complex conjugate() const
	{
		return Complex{m_re, -m_im};
	}
	Complex sqrt()
	{
		// d = x + iy
		// d2 = x2 + 2xyi - y2
		// d2 = x2 - y2 + i(2xy)
		// d^2 = D
		// x2 - y2 + 2xy = Re(D) + Im(D)
		// | x2 - y2 = m_re
		// | 2xy     = m_im
		// | x2 + y2 = mod
		// x = sqrt((mod + m_re)/2)
		// y = sqrt((mod - m_re)/2)
		Complex c(0, 0);
		float mod = this->module();
		c.m_re = std::sqrt((mod + m_re)/2);
		c.m_im = std::sqrt((mod - m_re)/2);
		return c;
	}
	Complex pow(int n)
	{
		Complex c{m_re, m_im};
		for (int i = 0 ; i < n - 1; i++)
		{
			c = c.mult(c);
		}
		return c;
	}
};

// (3 + 4i)(1 + i) = 3 + 3i + 4i - 4
// (sqrt(2) + sqrt(2)i)(sqrt(2) + sqrt(2)i) = 2 + 2*2*2i -2 = 8i
int main(int ac, char *av[])
{
	if (ac != 2)
		return 0;
	std::vector<Complex> c_vec;

	for (int i = 0 ; i < std::atoi(av[1]) ; i++)
	{
		std::random_device dev;
		std::mt19937 rng(dev());
		std::uniform_real_distribution<> dist(1.0, 100.0);
		c_vec.push_back(Complex{(float)dist(rng), (float)dist(rng)});
	}
	// for (auto c : c_vec)
	// 	std::cout << c << "|" << c.pow(2) << '\n';
	Complex c = {1, 1};
	for (int i = 0 ; i < 10 ; i++)
	{
		c = c.pow(2);
		c = c.div((Complex)
		{
			2, 0
		});
		std::cout << c << '\n';
	}
}
