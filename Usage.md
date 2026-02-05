# Usage section

Is this section is the *notgnu-make* usage.

*What's notgnu-make?* Basically it's a *make* copy BUT it's not from gnu. Why would i care if make is from gnu? i dont know, this is just a hobby and i wanted to recreate *make*.

## Basic syntax

The syntax is almost as *make* but it's just a little different as expected.
For example: If you want to declare a variable. you'll do as follows: `VarName; VarValue` It's very simple, using the semicolon as the separator from the variable name and the variable value.

Minimal Code:
```makefile
Var1; Var1Value, This is a string!,

dependency:
	@echo this is a dependency.
Function1: dependency
	@echo %Var1#this-is-not-part-of-the-variable-name that was a string!!!
```

In this example we're using **Variables**, It's very easy to define. And then we have the **Functions**, it's just like make.  

In the **Functions** we can use the functions dependencies (That's how i call it) int the Function1 section.

Look closely. At the final of variable name is a '**#**', that is use to end the variable entry name.

### Pre-defined variables

There are a few pre-defined variables. There are:

- DIR - The actual dir in use

- MAKE - The notgnu-make full path

  