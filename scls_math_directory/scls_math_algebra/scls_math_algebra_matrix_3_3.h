//******************
//
// scls_math_algebra_matrix_3_3.h
//
//******************
// Presentation :
//
// SCLS is a project containing base functions for C++.
// It can also be use in any projects.
//
// The Math "Carl" part represents the mathematical part of SCLS.
// It is named after one one of the greatest mathematician of all times, Carl Freiderich Gauss.
//
// This file contains some tools to handle optimized 3 X 3 real matrix.
//
//******************
//
// License (LGPL V3.0) :
//
// Copyright (C) 2024 by Aster System, Inc. <https://aster-system.github.io/aster-system/>
// This file is part of SCLS.
// SCLS is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// SCLS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with SCLS. If not, see <https://www.gnu.org/licenses/>.
//

#ifndef SCLS_MATH_ALGEBRA_MATRIX_3_3
#define SCLS_MATH_ALGEBRA_MATRIX_3_3

#include "../scls_math_3d_core.h"

// The namespace "scls" is used to simplify the all.
namespace scls {
    class Matrix_3_3 {
        // Class representing a real matrix 3 X 3
    public:
        // Constructor / destructor
        Matrix_3_3();
        virtual ~Matrix_3_3() = default;

        // Static constructor
        static Matrix_3_3 from_column(const Point_3D& column_1, const Point_3D& column_2, const Point_3D& column_3);

        // Calculate the determinant
        double calculate_determinant() const;

        // Inverse the matrix
        Matrix_3_3 inverse() const;

        // Product
        Matrix_3_3 product(const Matrix_3_3& matrix) const;

        // Point product
        Point_3D product_point(const Point_3D& point) const;

        // Return the matrix to an std::string
        std::string to_std_string() const;

    private :
        // Coefficients
        double a_1_1 = 0;
        double a_1_2 = 0;
        double a_1_3 = 0;
        double a_2_1 = 0;
        double a_2_2 = 0;
        double a_2_3 = 0;
        double a_3_1 = 0;
        double a_3_2 = 0;
        double a_3_3 = 0;
    };
}

#endif // SCLS_MATH_ALGEBRA_MATRIX_3_3
