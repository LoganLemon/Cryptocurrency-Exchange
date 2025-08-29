# Contributing to Cryptocurrency Exchange Simulator

Thank you for your interest in contributing to this project! This document provides guidelines for contributing.

## Getting Started

1. Fork the repository
2. Clone your fork locally
3. Create a new branch for your feature or bugfix
4. Make your changes
5. Test your changes thoroughly
6. Submit a pull request

## Development Environment

### Prerequisites
- C++23 compatible compiler
- Git for version control
- Text editor or IDE of your choice

### Building the Project
```bash
# Compile the project
g++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23

# Run tests
./Simulator
# Choose option 2 to run tests
```

## Code Style Guidelines

### General Principles
- Follow existing code style and naming conventions
- Write clear, readable code with meaningful variable names
- Add comments for complex logic
- Keep functions focused and concise

### Naming Conventions
- **Classes**: PascalCase (e.g., `Exchange`, `Account`)
- **Functions**: PascalCase (e.g., `MakeDeposit`, `AddOrder`)
- **Variables**: camelCase (e.g., `username`, `orderAmount`)
- **Constants**: UPPER_CASE (e.g., `MAX_ORDER_SIZE`)
- **File names**: lowercase with underscores (e.g., `exchange.cpp`)

### Code Formatting
- Use 4 spaces for indentation (no tabs)
- Place opening braces on the same line for functions and classes
- Use meaningful variable names
- Limit line length to 100 characters when practical

### Example Code Style
```cpp
class Exchange {
    private:
        std::vector<Order> openOrders;
        
    public:
        bool AddOrder(const Order& order) {
            if (ValidateOrder(order)) {
                openOrders.push_back(order);
                return true;
            }
            return false;
        }
};
```

## What to Contribute

### Bug Fixes
- Fix compilation errors
- Resolve logic errors in trading algorithms
- Improve error handling

### New Features
- Additional order types (market orders, stop-loss)
- Order cancellation functionality
- Performance optimizations
- Enhanced user interface
- Additional test cases

### Documentation
- Improve code comments
- Add usage examples
- Update README with new features
- Write tutorials or guides

### Testing
- Add unit tests for new functionality
- Create integration tests
- Test edge cases and error conditions
- Performance testing

## Submitting Changes

### Pull Request Process
1. Ensure your code compiles without warnings
2. Run existing tests to ensure nothing is broken
3. Add tests for new functionality
4. Update documentation as needed
5. Create a clear pull request description

### Pull Request Template
```
## Description
Brief description of changes made.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Documentation update
- [ ] Performance improvement
- [ ] Code refactoring

## Testing
- [ ] Code compiles without warnings
- [ ] Existing tests pass
- [ ] New tests added for new functionality
- [ ] Manual testing completed

## Screenshots (if applicable)
Add screenshots of new features or UI changes.
```

## Issue Reporting

### Before Submitting an Issue
- Check if the issue already exists
- Ensure you can reproduce the issue
- Gather relevant information (compiler version, OS, etc.)

### Issue Template
```
## Bug Description
Clear description of the bug.

## Steps to Reproduce
1. Step one
2. Step two
3. Step three

## Expected Behavior
What should happen.

## Actual Behavior
What actually happens.

## Environment
- OS: [e.g., Ubuntu 22.04, macOS 13.0, Arch Linux]
- Compiler: [e.g., GCC 11.3, Clang 14.0]
- C++ Standard: [e.g., C++23]
```

## Code Review Process

### For Contributors
- Respond to feedback promptly
- Be open to suggestions and changes
- Keep pull requests focused and atomic
- Update your branch if conflicts arise

### For Reviewers
- Be constructive and helpful
- Focus on code quality and functionality
- Test the changes locally when possible
- Provide specific, actionable feedback

## Community Guidelines

### Be Respectful
- Use welcoming and inclusive language
- Respect different viewpoints and experiences
- Accept constructive criticism gracefully
- Focus on what's best for the community

### Communication
- Use clear, professional language
- Be patient with newcomers
- Help others learn and grow
- Share knowledge and best practices

## Getting Help

### Where to Ask Questions
- Create an issue for bugs or feature requests
- Use discussions for general questions
- Check existing documentation first

### Resources
- [C++ Reference](https://cppreference.com/)
- [Modern C++ Guidelines](https://isocpp.github.io/CppCoreGuidelines/)
- [Git Documentation](https://git-scm.com/doc)

## Recognition

Contributors will be recognized in the following ways:
- Listed in the project's contributors section
- Mentioned in release notes for significant contributions
- Given credit in commit messages and pull requests

## License

By contributing to this project, you agree that your contributions will be licensed under the same license as the project (MIT License).

Thank you for contributing to the Cryptocurrency Exchange Simulator!
