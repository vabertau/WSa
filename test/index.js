const animateStats = () => {
	const statNumbers = document.querySelectorAll('.stat-number');
	const observer = new IntersectionObserver((entries) => {
		entries.forEach(entry => {
			if (entry.isIntersecting) {
				entry.target.style.animation = 'fadeInUp 0.6s ease-out forwards';
			}
		});
	}, { threshold: 0.5 });

	statNumbers.forEach(stat => observer.observe(stat));
};

const animateFeatures = () => {
	const featureCards = document.querySelectorAll('.feature-card');
	const observer = new IntersectionObserver((entries) => {
		entries.forEach((entry, index) => {
			if (entry.isIntersecting) {
				setTimeout(() => {
					entry.target.style.animation = 'fadeInUp 0.6s ease-out forwards';
				}, index * 100);
			}
		});
	}, { threshold: 0.2 });

	featureCards.forEach(card => observer.observe(card));
};

const parallaxEffect = () => {
	const hero = document.querySelector('.hero-section');
	window.addEventListener('scroll', () => {
		const scrolled = window.pageYOffset;
		const rate = scrolled * -0.5;
		hero.style.transform = `translateY(${rate}px)`;
	});
};

const animateStatusBadge = () => {
	const badge = document.querySelector('.status-badge');
	const indicator = document.querySelector('.status-indicator');

	setInterval(() => {
		indicator.style.boxShadow = '0 0 20px #00f2fe';
		setTimeout(() => {
			indicator.style.boxShadow = 'none';
		}, 500);
	}, 2000);
};

document.addEventListener('DOMContentLoaded', () => {
	animateStats();
	animateFeatures();
	parallaxEffect();
	animateStatusBadge();
});

document.querySelectorAll('a[href^="#"]').forEach(anchor => {
	anchor.addEventListener('click', function (e) {
		e.preventDefault();
		const target = document.querySelector(this.getAttribute('href'));
		if (target) {
			target.scrollIntoView({
				behavior: 'smooth',
				block: 'start'
			});
		}
	});
});