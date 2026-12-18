//******************
//
// scls_math_algebra_matrix_3_3.cpp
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
// This file contains the source code of "scls_math_algebra_matrix_3_3.h".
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

#include "../../scls_math_directory/scls_math_algebra/scls_math_algebra_matrix_3_3.h"

// The namespace "scls" is used to simplify the all.
namespace scls {

    // Constructor / destructor
    Matrix_3_3::Matrix_3_3(){}

    // Static constructor
    Matrix_3_3 Matrix_3_3::from_column(const Point_3D& column_1, const Point_3D& column_2, const Point_3D& column_3){
        Matrix_3_3 to_return;
        to_return.a_1_1 = column_1.x();to_return.a_2_1 = column_1.y();to_return.a_3_1 = column_1.z();
        to_return.a_1_2 = column_2.x();to_return.a_2_2 = column_2.y();to_return.a_3_2 = column_2.z();
        to_return.a_1_3 = column_3.x();to_return.a_2_3 = column_3.y();to_return.a_3_3 = column_3.z();
        return to_return;
    };

    // Calculate the determinant
    double Matrix_3_3::calculate_determinant() const {return a_1_1 * (a_2_2 * a_3_3 - a_3_2 * a_2_3) - a_2_1 * (a_1_2 * a_3_3 - a_3_2 * a_1_3) + a_3_1 * (a_1_2 * a_2_3 - a_2_2 * a_1_3);}

    // Inverse the matrix
    Matrix_3_3 Matrix_3_3::inverse() const {
        double i = 1.0 / calculate_determinant();
        Matrix_3_3 t = Matrix_3_3();
        t.a_1_1 = (a_2_2 * a_3_3 - a_3_2 * a_2_3) * i;
        t.a_1_2 = (a_1_2 * a_3_3 - a_3_2 * a_1_3) * -i;
        t.a_1_3 = (a_1_2 * a_2_3 - a_2_2 * a_1_3) * i;
        t.a_2_1 = (a_2_1 * a_3_3 - a_2_3 * a_3_1) * -i;
        t.a_2_2 = (a_1_1 * a_3_3 - a_1_3 * a_3_1) * i;
        t.a_2_3 = (a_1_1 * a_2_3 - a_2_1 * a_1_3) * -i;
        t.a_3_1 = (a_2_1 * a_3_2 - a_3_1 * a_2_2) * i;
        t.a_3_2 = (a_1_1 * a_3_2 - a_3_1 * a_1_2) * -i;
        t.a_3_3 = (a_1_1 * a_2_2 - a_2_1 * a_1_2) * i;
        return t;
    }

    // Product
    Matrix_3_3 Matrix_3_3::product(const Matrix_3_3& matrix) const{
        Matrix_3_3 t = Matrix_3_3();
        t.a_1_1 = a_1_1 * matrix.a_1_1 + a_1_2 * matrix.a_2_1 + a_1_3 * matrix.a_3_1;
        t.a_1_2 = a_1_1 * matrix.a_1_2 + a_1_2 * matrix.a_2_2 + a_1_3 * matrix.a_3_2;
        t.a_1_3 = a_1_1 * matrix.a_1_3 + a_1_2 * matrix.a_2_3 + a_1_3 * matrix.a_3_3;
        t.a_2_1 = a_2_1 * matrix.a_1_1 + a_2_2 * matrix.a_2_1 + a_2_3 * matrix.a_3_1;
        t.a_2_2 = a_2_1 * matrix.a_1_2 + a_2_2 * matrix.a_2_2 + a_2_3 * matrix.a_3_2;
        t.a_2_3 = a_2_1 * matrix.a_1_3 + a_2_2 * matrix.a_2_3 + a_2_3 * matrix.a_3_3;
        t.a_3_1 = a_3_1 * matrix.a_1_1 + a_3_2 * matrix.a_2_1 + a_3_3 * matrix.a_3_1;
        t.a_3_2 = a_3_1 * matrix.a_1_2 + a_3_2 * matrix.a_2_2 + a_3_3 * matrix.a_3_2;
        t.a_3_3 = a_3_1 * matrix.a_1_3 + a_3_2 * matrix.a_2_3 + a_3_3 * matrix.a_3_3;
        return t;
    }

    // Point product
    Point_3D Matrix_3_3::product_point(const Point_3D& point) const {return Point_3D(a_1_1 * point.x() + a_1_2 * point.y() + a_1_3 * point.z(), a_2_1 * point.x() + a_2_2 * point.y() + a_2_3 * point.z(), a_3_1 * point.x() + a_3_2 * point.y() + a_3_3 * point.z());}

    // Return the matrix to an std::string
    std::string Matrix_3_3::to_std_string() const {return std::to_string(a_1_1) + std::string(" ") + std::to_string(a_1_2) + std::string(" ") + std::to_string(a_1_3) + std::string("\n") + std::to_string(a_2_1) + std::string(" ") + std::to_string(a_2_2) + std::string(" ") + std::to_string(a_2_3) + std::string("\n") + std::to_string(a_3_1) + std::string(" ") + std::to_string(a_3_2) + std::string(" ") + std::to_string(a_3_3);}
}
