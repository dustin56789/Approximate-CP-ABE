# cpabe

# [Introduction](https://react.dev/) &middot;


* This is a lattice-based ciphertext-policy attribute-based encryption (CP-ABE) system with resistance against quantum attacks.
* Under the framework of [1], the system adopts the smaller matrix G from [2] to optimize execution time and storage space.

[1]	P. Datta, I. Komargodski, B. Waters, "Decentralized multi-authority ABE for DNF’s from LWE," in Annual International Conference on the Theory and Applications of Cryptographic Techniques, pp. 177-209, 2021.
[2] Y. Chen, N. Genise, P. Mukherjee, "Approximate trapdoors for lattices and smaller hash-and-sign signatures," in Advances in Cryptology-ASIACRYPT 2019, LNCS vol. 11923, Springer, pp. 3-32, 2019.

1. Go to cp-abe\cpabe\x64\Release\ and directly enter the commands in the command prompt:
     cpabe.exe 4B021
     decrypt.exe
2. The development environment is Visual Studio 2020.
3. After downloading the environment, open cp-abe\cpabe\cpabe.sln.
4. In the solution cpabe.sln, there are two projects: cpabe and decrypt.
5. Select the C++ version: Right-click the project → Properties → General → C++ Language Standard → Latest C++.
6. To output the executable file: Right-click the project and select Build. The output location is cp-abe\cpabe\x64\Release. You can also directly use the shortcut in cp-abe\cpabe.
7. enmain.cpp and demain.cpp contain the main() function.
8. Parameters:
     n: Related to the system matrix size.
     atr_num: Number of attributes. Must match the number of rows in the access matrix. Currently designed for 8, 16, 32, 64, 128.
     begin: Determines the starting exponent of non-zero power elements in the G row.
     end: Determines the ending exponent of non-zero power elements in the G row.
     b: Base of the exponentiation elements in G.
     q: Sampling range.
9. The access matrix is located at cp-abe\cpabe\x64\Release\acsmtx.
10. The folder cp-abe\cpabe\x64\Release\cipher_file contains the output files: PK, MSK, SK, C1, C2, msg.

Notes:
When n=1024, 512, or atr_num = 128 or 64, the runtime will be very long. Under these parameter settings, the output PK and MSK files will take up a large amount of storage space (around 50–60 GB). It is recommended to first comment out the get_file() function in setup().
