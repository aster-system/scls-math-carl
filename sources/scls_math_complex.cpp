/*
 * scls_math_complex.cpp
 *
 *  Created on: 7 déc. 2025
 *      Author: mmatt
 */

// Include the good header file
#include "../scls_math.h"

//*********
//
// The Complex part
//
//*********

// The namespace "scls" is used to simplify the all.
namespace scls {

    // Clone
    void Complex::algebra_clone(Algebra_Element* e) const{reinterpret_cast<Complex*>(e)->a_real = a_real;reinterpret_cast<Complex*>(e)->a_imaginary = a_imaginary;};
    std::shared_ptr<Algebra_Element> Complex::algebra_clone() const{std::shared_ptr<Algebra_Element>f=new_algebra_element();algebra_clone(f.get());return f;};
    std::shared_ptr<Algebra_Element> Complex::new_algebra_element() const{std::cout << "L" << std::endl;return std::make_shared<Complex>(0);};
    std::shared_ptr<Algebra_Element> Complex::new_algebra_element(std::string content) const{std::cout << "M" << std::endl;return std::make_shared<Complex>(string_to_complex(content));};

    // Type of the object
    std::string Complex::algebra_type_name() const{return std::string("complex");};

    // Returns a fraction from a std::string
    Complex Complex::from_std_string(std::string content){return string_to_complex(content);}

    // Returns if two elements are equal or not
	bool Complex::is_equal(Algebra_Element* other) const {
		return a_real.is_equal(&reinterpret_cast<Complex*>(other)->a_real) && a_imaginary.is_equal(&reinterpret_cast<Complex*>(other)->a_imaginary);
	}

    // Evaluate a relation of this element with another one
    Algebra_Element::Relation_State Complex::evaluate_relation(Algebra_Element* other, std::string relation) {
        return Relation_State::RS_Not_In_Relation;
    }

    // Operates this element with another one
	void Complex::operate(Algebra_Element* other, std::string operation){
		if(operation == "+"){_add(*reinterpret_cast<Complex*>(other));}
		else if(operation == "*"){_multiply(*reinterpret_cast<Complex*>(other));}
		else if(operation == "/"){_divide(*reinterpret_cast<Complex*>(other));}
		else {scls::print("Warning", "SCLS Math Carl", "Unknown operator \"" + operation + "\" for complex numbers.");}
	}

	// Returns the neutral of known operations
    std::shared_ptr<Algebra_Element> Complex::operation_neutral(std::string operation) const {
        if(operation == std::string_view("+")){return std::make_shared<Complex>(0);}
        else if(operation == std::string_view("*")){return std::make_shared<Complex>(1);}
        return std::shared_ptr<Complex>();
    }

	// Return the value of the object in C++
	std::string Complex::to_cpp() const {return std::string("scls::Complex(") + std::to_string(a_real.to_double()) + std::string(" ,") + std::to_string(a_imaginary.to_double()) + std::string(")");}

	// Return the value of the object in GLSL
    void Complex::to_glsl_operator(std::string& to_return, const Algebra_Operator* used_operator, const std::vector<std::shared_ptr<Algebra_Element>>& elements) const {
        std::cout << "A " << used_operator->name() << std::endl;

        if (used_operator->name() == std::string_view("+")) {
            to_return = elements.at(0).get()->to_glsl();
            for(int i = 1;i<static_cast<int>(elements.size());i++) {
                to_return = std::string("add_complex(") + to_return + std::string(", ");
                to_return += elements.at(i).get()->to_glsl();
                to_return += std::string(")");
            }
        }
        else if (used_operator->name() == std::string_view("*")) {
            to_return = elements.at(0).get()->to_glsl();
            for(int i = 1;i<static_cast<int>(elements.size());i++) {
                to_return = std::string("multiply_complex(") + to_return + std::string(", ");
                to_return += elements.at(i).get()->to_glsl();
                to_return += std::string(")");
            }
        }
        else if(used_operator->name() == std::string_view("exp")) {to_return += std::string("exp_complex(") + elements.at(0).get()->to_glsl() + std::string(")");}
        else {Algebra_Element::to_glsl_operator(to_return, used_operator, elements);}
    }
    std::string Complex::to_glsl() const {return std::string("vec2(") + a_real.to_glsl() + ", " + a_imaginary.to_glsl() + std::string(")");}

    // Returns the Complex to a simple std::string
    std::string Complex::to_mathml(Textual_Math_Settings* settings) const {
        if(imaginary() == 0){return real().to_mathml(settings);}
        else if(real() == 0){return to_std_string_simple(settings);}
        return std::string("(") + to_std_string_simple(settings) + std::string(")");
    }
    std::string Complex::to_std_string_simple(unsigned int max_number_size, Textual_Math_Settings* settings) const {
        // Asserts
        if(real() == 0 && imaginary() == 0 && settings != 0 && !settings->hide_if_0()){return std::string("0");}

        std::string to_return = "";
        if(real() != 0) {
            if(settings == 0 || settings->complex_double() == -1){to_return += real().to_std_string(max_number_size, settings) + " ";}
            else{to_return += format_number_to_text(real().to_double(), settings->complex_double()) + " ";}
        }
        if(imaginary() != 0) {
            if(imaginary() > 0) {to_return += "+ ";}
            else {to_return += "- ";}
            if(settings == 0 || settings->complex_double() == -1){to_return += imaginary().abs().to_std_string(max_number_size, settings) + "i";}
            else{to_return += format_number_to_text(std::abs(imaginary().to_double()), settings->complex_double()) + "i";}
        }
        while(to_return.size() > 0 && to_return[to_return.size() - 1] == ' ') to_return = to_return.substr(0, to_return.size() - 1);
        if(to_return == "") to_return = "0";
        return to_return;
    };

    //*********
    //
    // Operator methods
    //
    //*********

    // Divides the Complex with a Complex
    void Complex::_divide(Complex const& obj) {
        _multiply(obj.conjugate());
        Complex real_denominateur = obj * obj.conjugate();
        a_imaginary = a_imaginary / real_denominateur.imaginary();
        a_real = a_real / real_denominateur.real();
    };

    // Divides the Complex with a Complex
    Complex Complex::_divide_without_modification(Complex const& obj) const {
        // Simplifications
        if(a_imaginary == 0 && obj.a_imaginary == 0){return Complex(a_real / obj.a_real);}

        Complex new_complex = Complex(a_real, a_imaginary);
        new_complex._multiply(obj.conjugate());
        Complex real_denominateur = obj * obj.conjugate();
        new_complex.a_imaginary = new_complex.a_imaginary / real_denominateur.real();
        new_complex.a_real = new_complex.a_real / real_denominateur.real();
        return new_complex;
    };

    // Multiplies the Complex with a Complex
    void Complex::_multiply(Complex const& obj) {
        Double new_imaginary = real() * obj.imaginary() + imaginary() * obj.real();
        Double new_real = real() * obj.real() - (imaginary() * obj.imaginary());
        a_imaginary = new_imaginary;
        a_real = new_real;
    };

	// Returns a complex from a std::string (indev)
    Complex string_to_complex(std::string source) {
	    Complex to_return(Fraction(0));

	    // Cut the number by + operator
	    std::vector<std::string> cutted = cut_string(source, "+");
	    for(int i = 0;i<static_cast<int>(cutted.size());i++){if(cutted[i] == ""){cutted.erase(cutted.begin()+i);i--;}}
	    if(cutted.size() > 0) {
            // First part of a complex number
            bool is_imaginary = false;
            std::string& current_string = cutted[0];
            // Special cases
            if(current_string == "i") to_return.set_imaginary(Fraction(1));
            else {
                // Analyse the part
                if(current_string[0] == 'i') {is_imaginary = true;current_string=current_string.substr(1,current_string.size()-1);}
                else if(current_string[current_string.size()-1] == 'i') {is_imaginary = true;current_string=current_string.substr(0,current_string.size()-1);}
                // Get the number
                Fraction current_number = Fraction::from_std_string(current_string);
                if(is_imaginary) {
                    to_return.set_imaginary(current_number);
                } else {
                    to_return.set_real(current_number);
                }
            }
	    }

	    return to_return;
	};

	// Multiplciation operator
    Complex operator*(int obj_1, Complex obj){ return obj._multiply_without_modification(obj_1); };
	// Stream operator overloading (indev)
    std::ostream& operator<<(std::ostream& os, const Complex& obj){ os << "Complex : " << obj.real().to_double() << " + " << obj.imaginary().to_double() << "i" ; return os; };
}


