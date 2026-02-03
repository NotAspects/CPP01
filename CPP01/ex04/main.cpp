#include <iostream>
#include <fstream>

# define ERR_ARGS   1
# define ERR_INPUT  2
# define ERR_OUTPUT 3

static int	printError(int err)
{
	if (err == ERR_ARGS)
		std::cerr << "Error: wrong number of arguments, use ./replace file s1 s2" << std::endl;
	else if (err == ERR_INPUT)
		std::cerr << "Error: could not open input file" << std::endl;
	else if (err == ERR_OUTPUT)
		std::cerr << "Error: could not create output file" << std::endl;
	return (1);
}

static void	replace(std::ostream& out, const std::string& line, const std::string& s1, const std::string& s2)
{
	size_t	start;
	size_t	pos;

	if (s1.empty())
	{
		out << line;
		return ;
	}
	start = 0;
	while ((pos = line.find(s1, start)) != std::string::npos)
	{
		out << line.substr(start, pos - start) << s2;
		start = pos + s1.length();
	}
	out << line.substr(start);
}

int	main(int argc, char** argv)
{
	std::ifstream	fileIn;
	std::ofstream	fileOut;
	std::string		line;
	std::string		fileReplace;

	if (argc != 4)
		return (printError(ERR_ARGS));

	fileIn.open(argv[1]);
	if (!fileIn.is_open())
		return (printError(ERR_INPUT));

	fileReplace = std::string(argv[1]) + ".replace";
	fileOut.open(fileReplace.c_str());
	if (!fileOut.is_open())
	{
		fileIn.close();
		return (printError(ERR_OUTPUT));
	}

	while (std::getline(fileIn, line))
	{
		replace(fileOut, line, argv[2], argv[3]);
		if (!fileIn.eof())
			fileOut << std::endl;
	}

	fileIn.close();
	fileOut.close();
	return (0);
}
