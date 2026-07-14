#pragma once

struct Body;
struct Contact;

bool Generate_Box_to_Box(
	Body& a,
	Body& b,
	Contact& contact
);
